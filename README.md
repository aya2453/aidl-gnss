# AIDL GNSS HAL Implementation

This is an Android AIDL GNSS HAL (Hardware Abstraction Layer) implementation based on Android's default sample.

## Overview

This HAL provides the interface between Android's location framework and GNSS hardware. It implements the AIDL interface introduced in Android 11+ for GNSS services.

## Key Components

### Core Files
- `Gnss.cpp/h` - Main GNSS service implementation
- `service.cpp` - HAL service entry point
- `Android.bp` - Build configuration

### Hardware Integration
- `GnssHwInterface.h` - Hardware abstraction interface
- `GnssHwInterfaceImpl.cpp` - Sample hardware implementation

### Extensions
- `AGnss` - Assisted GNSS support
- `GnssConfiguration` - Configuration interface
- `GnssMeasurementInterface` - Raw measurements
- `GnssNavigationMessageInterface` - Navigation messages
- `GnssBatching` - Location batching
- And more...

## Building

To build this HAL:

```bash
# In Android source tree
mm -j8
```

## Integration with Real Hardware

To integrate with actual GNSS hardware:

1. **Implement GnssHwInterface**
   - Replace `GnssHwInterfaceImpl.cpp` with your hardware-specific implementation
   - Implement communication with your GNSS chip (serial, I2C, SPI, etc.)
   - Parse NMEA or binary protocols from your hardware

2. **Key Integration Points**:
   ```cpp
   // In GnssHwInterfaceImpl.cpp
   bool init() {
       // Initialize your hardware
       // Open communication channels
       // Configure GNSS chip
   }
   
   bool start() {
       // Start positioning
       // Begin data collection
   }
   ```

3. **Data Flow**:
   - Hardware → `GnssHwInterface` → `Gnss` service → Android framework
   - Use callbacks to report:
     - Location updates
     - Satellite status
     - NMEA sentences
     - Raw measurements

## Configuration

The HAL can be configured via:
- `gnss-default.xml` - VINTF manifest
- `gnss-default.rc` - Init RC file
- Runtime configuration through `GnssConfiguration` interface

## Testing

Test the implementation:

```bash
# Check if service is running
adb shell ps -A | grep gnss

# View logs
adb logcat -s GnssAidl:V GnssHwInterface:V

# Test with GPS Status apps or:
adb shell cmd location providers add-test-provider gps
```

## Supported Features

- ✅ Basic positioning (GPS, GLONASS, etc.)
- ✅ NMEA output
- ✅ Satellite status reporting
- ✅ Raw GNSS measurements
- ✅ Assisted GPS (A-GPS)
- ✅ Configuration interface
- ✅ Power management
- ✅ Geofencing
- ✅ Navigation messages

## Performance Considerations

- Minimize blocking operations in callbacks
- Use appropriate threading for hardware communication
- Implement proper power management
- Cache assistance data when possible

## Troubleshooting

Common issues:

1. **Service not starting**: Check SELinux policies and init.rc
2. **No location updates**: Verify hardware initialization
3. **Poor accuracy**: Check antenna connection and sky view

## License

Licensed under the Apache License, Version 2.0