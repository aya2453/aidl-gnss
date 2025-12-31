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

#define LOG_TAG "GnssHwInterface"

#include "GnssHwInterface.h"
#include <android-base/logging.h>
#include <chrono>
#include <thread>

namespace aidl::android::hardware::gnss {

/**
 * Sample implementation of GnssHwInterface
 * Replace this with actual hardware integration
 */
class GnssHwInterfaceImpl : public GnssHwInterface {
  public:
    GnssHwInterfaceImpl() : mIsRunning(false), mMinIntervalMs(1000) {}

    bool init() override {
        LOG(INFO) << "GnssHwInterfaceImpl::init()";
        // Initialize hardware here
        // For example: open serial port, configure GPS chip, etc.
        
        // Sample initialization code:
        // mSerialPort = openSerialPort("/dev/ttyUSB0", 115200);
        // if (!mSerialPort) return false;
        // configureGpsChip();
        
        return true;
    }

    bool start() override {
        LOG(INFO) << "GnssHwInterfaceImpl::start()";
        if (mIsRunning) {
            return true;
        }
        
        mIsRunning = true;
        
        // Start hardware data collection thread
        mDataThread = std::thread([this]() {
            while (mIsRunning) {
                // Read data from hardware
                // Parse NMEA sentences or binary protocol
                // Call appropriate callbacks
                
                // Sample: Generate mock data for testing
                generateMockData();
                
                std::this_thread::sleep_for(std::chrono::milliseconds(mMinIntervalMs));
            }
        });
        
        return true;
    }

    bool stop() override {
        LOG(INFO) << "GnssHwInterfaceImpl::stop()";
        mIsRunning = false;
        
        if (mDataThread.joinable()) {
            mDataThread.join();
        }
        
        return true;
    }

    void cleanup() override {
        LOG(INFO) << "GnssHwInterfaceImpl::cleanup()";
        stop();
        // Release hardware resources
        // Close serial ports, release memory, etc.
    }

    void setMinInterval(uint32_t minIntervalMs) override {
        mMinIntervalMs = minIntervalMs;
    }

    void injectTime(int64_t timeMs, int64_t timeReferenceMs, int32_t uncertaintyMs) override {
        LOG(INFO) << "GnssHwInterfaceImpl::injectTime() timeMs=" << timeMs 
                  << " refMs=" << timeReferenceMs << " uncMs=" << uncertaintyMs;
        // Send time assistance data to hardware
    }

    void injectLocation(const GnssLocation& location) override {
        LOG(INFO) << "GnssHwInterfaceImpl::injectLocation() lat=" << location.latitudeDegrees 
                  << " lon=" << location.longitudeDegrees;
        // Send location assistance data to hardware
    }

    void deleteAidingData(GnssAidingData aidingDataFlags) override {
        LOG(INFO) << "GnssHwInterfaceImpl::deleteAidingData() flags=" 
                  << static_cast<int>(aidingDataFlags);
        // Clear assistance data in hardware
    }

    void setPositionMode(const PositionModeOptions& options) override {
        LOG(INFO) << "GnssHwInterfaceImpl::setPositionMode()";
        // Configure positioning mode in hardware
    }

    void setLocationCallback(LocationCallback callback) override {
        mLocationCallback = callback;
    }

    void setSvStatusCallback(SvStatusCallback callback) override {
        mSvStatusCallback = callback;
    }

    void setNmeaCallback(NmeaCallback callback) override {
        mNmeaCallback = callback;
    }

    int32_t getCapabilities() override {
        // Return actual hardware capabilities
        return static_cast<int32_t>(
            IGnssCallback::CAPABILITY_MEASUREMENTS |
            IGnssCallback::CAPABILITY_NAV_MESSAGES |
            IGnssCallback::CAPABILITY_LOW_POWER_MODE |
            IGnssCallback::CAPABILITY_SATELLITE_BLOCKLIST |
            IGnssCallback::CAPABILITY_CORRELATION_VECTOR |
            IGnssCallback::CAPABILITY_SATELLITE_PVT |
            IGnssCallback::CAPABILITY_ANTENNA_INFO
        );
    }

  private:
    void generateMockData() {
        // Generate mock location
        if (mLocationCallback) {
            GnssLocation location = {
                .gnssLocationFlags = 0x1FF,  // All fields valid
                .latitudeDegrees = 37.4219999 + (rand() % 100) * 0.00001,
                .longitudeDegrees = -122.0840575 + (rand() % 100) * 0.00001,
                .altitudeMeters = 5.0 + (rand() % 10) * 0.1,
                .speedMetersPerSec = 1.0 + (rand() % 5) * 0.1,
                .bearingDegrees = rand() % 360,
                .horizontalAccuracyMeters = 5.0,
                .verticalAccuracyMeters = 10.0,
                .speedAccuracyMetersPerSecond = 0.5,
                .bearingAccuracyDegrees = 2.0,
                .timestampMillis = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count()
            };
            mLocationCallback(location);
        }
        
        // Generate mock SV status
        if (mSvStatusCallback) {
            std::vector<IGnssCallback::GnssSvInfo> svList;
            for (int i = 1; i <= 12; i++) {
                IGnssCallback::GnssSvInfo sv = {
                    .svid = i,
                    .constellation = GnssConstellationType::GPS,
                    .cN0Dbhz = 20.0f + (rand() % 30),
                    .basebandCN0DbHz = 25.0f + (rand() % 25),
                    .elevationDegrees = 10.0f + (rand() % 80),
                    .azimuthDegrees = static_cast<float>(rand() % 360),
                    .carrierFrequencyHz = 1575420000,
                    .svFlag = static_cast<uint32_t>(
                        IGnssCallback::GnssSvFlags::HAS_EPHEMERIS_DATA |
                        IGnssCallback::GnssSvFlags::HAS_ALMANAC_DATA |
                        IGnssCallback::GnssSvFlags::USED_IN_FIX)
                };
                svList.push_back(sv);
            }
            mSvStatusCallback(svList);
        }
        
        // Generate mock NMEA
        if (mNmeaCallback) {
            auto now = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            
            // Generate time-based NMEA sentences
            auto t = std::chrono::system_clock::now();
            auto tt = std::chrono::system_clock::to_time_t(t);
            struct tm* timeinfo = gmtime(&tt);
            
            char timeStr[7];
            snprintf(timeStr, sizeof(timeStr), "%02d%02d%02d", 
                     timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
            
            std::string gpgga = "$GPGGA," + std::string(timeStr) + 
                               ",3741.2000,N,12208.5000,W,1,08,0.9,545.4,M,46.9,M,,*4B";
            mNmeaCallback(now, gpgga);
        }
    }
    
    std::atomic<bool> mIsRunning;
    std::atomic<uint32_t> mMinIntervalMs;
    std::thread mDataThread;
    
    LocationCallback mLocationCallback;
    SvStatusCallback mSvStatusCallback;
    NmeaCallback mNmeaCallback;
};

/**
 * Factory method implementation
 */
std::unique_ptr<GnssHwInterface> createGnssHwInterface() {
    return std::make_unique<GnssHwInterfaceImpl>();
}

}  // namespace aidl::android::hardware::gnss