# Desk Robot Code

## Hardware
Uses ESP32-S3 1.75in AMOLED dislay, available for purchase [here](https://www.waveshare.com/esp32-s3-touch-amoled-1.75.htm)

## Initialization (Draft)
This was developed using VSCode with the PlatformIO plugin. To set up in VSCode,
1. Install the PlatformIO plugin
2. Select the PlatformIO icon in the sidebar (looks like alien), then select PIOHome/Open --> Add Existing Project
    - I believe that libraries should autopopulate at this point in .pio/libdeps, may take some time
3. Build the code with the check icon on the bottom bar (PlatformIO:Build)
4. Plug in the device via USB-C and ensure that it is listed as a device by PlatformIO (PIOHome/Open --> Devices)
5. Upload the code with the arrow icon on the bottom bar (PlatformIO:Upload)
