// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include <string>
#include <string_view>

#include <catch2/catch_session.hpp>
#include <catch2/catch_test_macros.hpp>

#include "wpi/hal/DriverStation.h"
#include "wpi/hal/HAL.h"
#include "wpi/hal/UsageReporting.hpp"
#include "wpi/nt/NetworkTableInstance.hpp"
#include "wpi/nt/StringTopic.hpp"
#include "wpi/util/Synchronization.hpp"

extern "C" int HALSIM_InitExtension(void);

namespace {

bool IsCatchListCommand(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    std::string_view arg{argv[i]};
    if (arg == "--list-tests" || arg == "--list-tags" ||
        arg == "--list-reporters" || arg == "--list-listeners") {
      return true;
    }
  }
  return false;
}

}  // namespace

TEST_CASE("HALSimDSSocket RuntimeType", "[simulation][halsim_ds_socket]") {
  CHECK(HAL_RuntimeType::HAL_RUNTIME_SIMULATION == HAL_GetRuntimeType());
}

// Opt in explicitly because the extension binds the simulation ports.
TEST_CASE("HALSimDSSocket UsageAndVersions",
          "[simulation][halsim_ds_socket][.]") {
  REQUIRE(HALSIM_InitExtension() == 0);
  static thread_local std::string output;
  HAL_SetPrintErrorImpl(
      [](const WPI_String* line) { output.append(line->str, line->len); });

  HAL_ReportUsage("Language", "C++");
  CHECK(HAL_PublishWpilibVersion("2027.1.0 (C++)") == 0);
  CHECK(HAL_PublishVersion("Library", "1.2.3") == 0);
  CHECK(HAL_PublishCanVersion(3, 1234567, "Device", "4.5.6") == 0);
  CHECK(output.empty());

  HAL_ReportUsage(std::string(65, 'r'), "data");
  CHECK(output.contains("Error at HAL_ReportUsage"));
  CHECK(output.contains("64-byte"));
  CHECK(HAL_PublishVersion("Invalid/Name", "1.0") < 0);
  CHECK(output.contains("Error at HAL_PublishVersion"));
  CHECK(output.contains("Invalid/Name"));
  CHECK(HAL_PublishCanVersion(3, 1234567, std::string(55, 'd'), "1.0") < 0);
  CHECK(output.contains("Error at HAL_PublishCanVersion"));
  CHECK(output.contains("3/1234567/"));

  output.clear();
  const std::string longValue(33, 'x');
  HAL_ReportUsage("LongData", longValue);
  CHECK(output.contains("Warning at HAL_ReportUsage"));
  CHECK(output.contains("LongData"));
  CHECK(output.contains("truncated"));
  CHECK(HAL_PublishVersion("LongVersion", longValue) > 0);
  CHECK(output.contains("Warning at HAL_PublishVersion"));
  CHECK(HAL_PublishCanVersion(3, 1, "Device", longValue) > 0);
  CHECK(output.contains("Warning at HAL_PublishCanVersion"));
  CHECK(HAL_PublishWpilibVersion(longValue) > 0);
  CHECK(output.contains("Warning at HAL_PublishWpilibVersion"));
  HAL_SetPrintErrorImpl(nullptr);

  // Read the reports from the same simulation system server as the daemon.
  auto nt = wpi::nt::NetworkTableInstance::Create();
  nt.SetServer("127.0.0.1", 6810);
  nt.StartClient("HALSimDSSocketTest");
  auto checkReport = [&](std::string_view path, std::string_view expected) {
    CAPTURE(path);
    auto sub = nt.GetStringTopic(path).Subscribe("");
    CHECK(wpi::util::WaitForObject(sub.GetHandle(), 2.0, nullptr));
    CHECK(sub.Get() == expected);
  };
  checkReport("/Netcomm/Reporting/Usage/Language", "C++");
  const std::string truncated(32, 'x');
  checkReport("/Netcomm/Reporting/Usage/LongData", truncated);
  checkReport("/Netcomm/Reporting/Versions/31/0/WPILib", truncated);
  checkReport("/Netcomm/Reporting/Versions/31/0/LongVersion", truncated);
  checkReport("/Netcomm/Reporting/Versions/3/1/Device", truncated);
  checkReport("/Netcomm/Reporting/Versions/31/0/Library", "1.2.3");
  checkReport("/Netcomm/Reporting/Versions/3/1234567/Device", "4.5.6");
  nt.StopClient();
  wpi::nt::NetworkTableInstance::Destroy(nt);
}

int main(int argc, char** argv) {
  if (!IsCatchListCommand(argc, argv)) {
    HAL_Initialize();
  }
  return Catch::Session().run(argc, argv);
}
