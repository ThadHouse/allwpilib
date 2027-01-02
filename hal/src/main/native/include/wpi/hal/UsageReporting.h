// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include <stdint.h>

#include "wpi/util/string.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Reports usage of a resource of interest.  Repeated calls for the same
 * resource name replace the previous report. The Driver Station reports
 * an error if the resource name (including any instance suffix) exceeds
 * 64 UTF-8 bytes and a warning if the data is truncated.
 *
 * @param resource       the used resource name; convention is to suffix with
 *                       "[instanceNum]" for multiple instances of the same
 *                       resource
 * @param data           associated data, truncated to at most 32 UTF-8 bytes
 */
void HAL_ReportUsage(const struct WPI_String* resource,
                     const struct WPI_String* data);

/**
 * Publishes a version for a device on a CAN bus. The key "busId/deviceId/name"
 * must fit in 64 UTF-8 bytes. The key "31/0/Robot Controller" is reserved.
 *
 * @param busId bus containing the device
 * @param deviceId device identifier
 * @param name nonempty version name without a slash
 * @param version version string, truncated to at most 32 UTF-8 bytes
 * @return zero on success, positive for truncation, or negative on error
 */
int32_t HAL_PublishCanVersion(uint8_t busId, uint32_t deviceId,
                              const struct WPI_String* name,
                              const struct WPI_String* version);

/**
 * Publishes a version without a bus or device identifier.
 *
 * The version is published on bus 31 for device 0. The name must fit in
 * 59 UTF-8 bytes. The name "Robot Controller" is reserved.
 *
 * @param name nonempty version name without a slash
 * @param version version string, truncated to at most 32 UTF-8 bytes
 * @return zero on success, positive for truncation, or negative on error
 */
int32_t HAL_PublishVersion(const struct WPI_String* name,
                           const struct WPI_String* version);

/**
 * Publishes the WPILib version.
 *
 * @param version WPILib version string, truncated to at most 32 UTF-8 bytes
 * @return zero on success, positive for truncation, or negative on error
 */
int32_t HAL_PublishWpilibVersion(const struct WPI_String* version);

#ifdef __cplusplus
}  // extern "C"
#endif
