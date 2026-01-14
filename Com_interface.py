import serial
import time
import threading

#pip install pyserial

def read_from_arduino(ser, stop_event):
    while not stop_event.is_set():
        try:
            if ser.in_waiting > 0:
                response = ser.readline().decode().strip()
                if response:
                    print(f"Arduino: {response}")
        except (serial.SerialException, TypeError):
            print("Error reading from serial port.")
            break

def print_help():
    print("\n"  "==========================================================")
    print("Commands requiring a value:")
    print("  M<value> - Move by x motor encoder count (forward > 0, backward < 0)")
    print("  R<value> - Rotate by x motor encoder count (right > 0, left < 0)")
    print("  V<value> - Set motor speed (0-255)")
    print("  B<1 or 0> - Read distance (cm) from the sonar")
    print("          0 - show data once")
    print("          1 - show data in loop of M and R (turn ON or OFF)")
    print("  I<1 or 0> - Read values of IR sensors")
    print("          0 - show data once")
    print("          1 - show data in loop of M and R (turn ON or OFF)")
    print("Commands without a value:")
    print("  S - Stop immediately")
    print("  X - Swap motors (left/right)")
    print("  Y - Swap sensors (left/right)")
    print("  Z - Swap both (front/back)")
    print("Program commands:")
    print("  H - Help menu")
    print("  Q - Quit the program")
    print("==========================================================")

def main():
    arduino = None
    try:
        port_num = input("COM port number: ")
        port = "COM" + port_num
        baudrate = input("Baudrate: ")
        
        arduino = serial.Serial(port, int(baudrate), timeout=1)
        time.sleep(2) 
        print("Connection successful. Ready for commands.")

    except:
        print("Connection error")
        return

    stop_event = threading.Event()
    reader_thread = threading.Thread(target=read_from_arduino, args=(arduino, stop_event), daemon=True)
    reader_thread.start()

    print_help()

    try:
        while True:
            cmd = input().strip()

            if not cmd:
                continue

            if cmd == 'Q':
                break
            
            if cmd == 'H':
                print_help()
                continue

            try:
                arduino.write(cmd.encode())
            except:
                print("Error writing to serial port")
                break
    finally:
        stop_event.set()
        arduino.close()

main()