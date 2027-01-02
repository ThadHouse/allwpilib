// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

package org.wpilib.hardware.hal;

/**
 * Usage Reporting JNI Functions.
 *
 * @see "wpi/hal/UsageReporting.h"
 */
public class UsageReportingJNI extends JNIWrapper {
  /**
   * Reports usage of a resource of interest. Repeated calls for the same resource name replace the
   * previous report. The Driver Station reports an error if the resource name exceeds 64 UTF-8
   * bytes and a warning if the data is truncated.
   *
   * @param resource the used resource name
   * @param data associated data, truncated to at most 32 UTF-8 bytes
   */
  public static native void report(String resource, String data);

  /**
   * Publishes a version for a device on a CAN bus. The key {@code busId/deviceId/name} must fit in
   * 64 UTF-8 bytes. The key {@code 31/0/Robot Controller} is reserved.
   *
   * @param busId bus containing the device
   * @param deviceId device identifier
   * @param name nonempty version name without a slash
   * @param version version string, truncated to at most 32 UTF-8 bytes
   * @return zero on success, positive for truncation, or negative on error
   */
  public static native int publishCanVersion(int busId, int deviceId, String name, String version);

  /**
   * Publishes a version without a bus or device identifier. The name must fit in 59 UTF-8 bytes.
   * The name {@code Robot Controller} is reserved.
   *
   * @param name nonempty version name without a slash
   * @param version version string, truncated to at most 32 UTF-8 bytes
   * @return zero on success, positive for truncation, or negative on error
   */
  public static native int publishVersion(String name, String version);

  /**
   * Publishes the WPILib version.
   *
   * @param version WPILib version string, truncated to at most 32 UTF-8 bytes
   * @return zero on success, positive for truncation, or negative on error
   */
  public static native int publishWpilibVersion(String version);

  /** Utility class. */
  private UsageReportingJNI() {}
}
