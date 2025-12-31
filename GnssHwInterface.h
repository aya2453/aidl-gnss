/*
 * Copyright (C) 2024 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <aidl/android/hardware/gnss/GnssLocation.h>
#include <aidl/android/hardware/gnss/IGnssCallback.h>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace aidl::android::hardware::gnss {

/**
 * Interface for GNSS hardware integration
 * Implement this interface to connect to actual GNSS hardware
 */
class GnssHwInterface {
  public:
    using LocationCallback = std::function<void(const GnssLocation&)>;
    using SvStatusCallback = std::function<void(const std::vector<IGnssCallback::GnssSvInfo>&)>;
    using NmeaCallback = std::function<void(int64_t timestamp, const std::string& nmea)>;

    virtual ~GnssHwInterface() = default;

    /**
     * Initialize the GNSS hardware
     * @return true if initialization successful
     */
    virtual bool init() = 0;

    /**
     * Start GNSS positioning
     * @return true if start successful
     */
    virtual bool start() = 0;

    /**
     * Stop GNSS positioning
     * @return true if stop successful
     */
    virtual bool stop() = 0;

    /**
     * Clean up and release hardware resources
     */
    virtual void cleanup() = 0;

    /**
     * Set the minimum time between fixes
     * @param minIntervalMs minimum interval in milliseconds
     */
    virtual void setMinInterval(uint32_t minIntervalMs) = 0;

    /**
     * Inject time information
     * @param timeMs GPS time in milliseconds
     * @param timeReferenceMs reference time in milliseconds
     * @param uncertaintyMs uncertainty in milliseconds
     */
    virtual void injectTime(int64_t timeMs, int64_t timeReferenceMs, int32_t uncertaintyMs) = 0;

    /**
     * Inject location information (for assisted GPS)
     * @param location injected location
     */
    virtual void injectLocation(const GnssLocation& location) = 0;

    /**
     * Delete aiding data
     * @param aidingDataFlags flags indicating which data to delete
     */
    virtual void deleteAidingData(GnssAidingData aidingDataFlags) = 0;

    /**
     * Set position mode options
     * @param options positioning mode options
     */
    virtual void setPositionMode(const PositionModeOptions& options) = 0;

    /**
     * Register callbacks
     */
    virtual void setLocationCallback(LocationCallback callback) = 0;
    virtual void setSvStatusCallback(SvStatusCallback callback) = 0;
    virtual void setNmeaCallback(NmeaCallback callback) = 0;

    /**
     * Get hardware capabilities
     * @return capability flags
     */
    virtual int32_t getCapabilities() = 0;
};

/**
 * Factory method to create hardware interface instance
 * Implement this in your hardware-specific library
 */
std::unique_ptr<GnssHwInterface> createGnssHwInterface();

}  // namespace aidl::android::hardware::gnss