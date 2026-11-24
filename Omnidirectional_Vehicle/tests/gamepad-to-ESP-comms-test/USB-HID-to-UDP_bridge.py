import socket
import struct
import time
import pygame

ESP_IP = "192.168.4.1"
ESP_PORT = 4210

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

pygame.init()
pygame.joystick.init()

if pygame.joystick.get_count() == 0:
    print("USB HID controller not found!")
    exit()

joy = pygame.joystick.Joystick(0)
joy.init()
print(f"Connected: {joy.get_name()}")

try:
    while True:
        pygame.event.pump()  # Axis state refresh

        # Axis index (0, 1, 2) - check mapping against controller!!!
        vx = -joy.get_axis(1)  # Left stick - Y-axis
        vy = joy.get_axis(0)  # Left stick - X-axis
        wz = joy.get_axis(2)  # Right stick - Rotation axis

        # Pack 3 floats (little-endian '<fff' - matches ESP32)
        packet = struct.pack('<fff', vx, vy, wz)
        sock.sendto(packet, (ESP_IP, ESP_PORT))

        time.sleep(0.05)  # 20 Hz
except KeyboardInterrupt:
    print("Terminated.")