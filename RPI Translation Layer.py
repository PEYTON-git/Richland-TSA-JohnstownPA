import serial

# Update this when we figure out which port the ESP uses
ESP32_PORT = '/dev/ttyUSB0'
BAUD_RATE = 115200

def main():
    print(f"Connecting to ESP32 on {ESP32_PORT}...")
    try:
        # Open the USB serial connection to the ESP32
        ser = serial.Serial(ESP32_PORT, BAUD_RATE, timeout=1)
        print("Connected! Listening for Wi-Fi packets...\n")
        print(f"{'CHANNEL':<10} | {'RSSI (dBm)':<15} | {'PACKET SIZE'}")
        print("-" * 45)

        while True:
            if ser.in_waiting > 0:
                # Read the incoming stream from the ESP32
                line = ser.readline().decode('utf-8', errors='ignore').strip()
                
                # Parse the CSV format sent by our C++ code
                if line and len(line.split(',')) == 3:
                    channel, rssi, length = line.split(',')
                    print(f"Ch: {channel:<6} | {rssi:<15} | {length} bytes")
                    
    except serial.SerialException:
        print(f"Error: Could not open {ESP32_PORT}. Check your USB connection.")
    except KeyboardInterrupt:
        print("\nStopping packet monitor.")
    finally:
        if 'ser' in locals() and ser.is_open:
            ser.close()

if __name__ == "__main__":
    main()