#import pwm time and board
import pwmio
import time
from board import GP16

# Create PWM at 50 Hz 
servo = pwmio.PWMOut(GP16, frequency=50)

#set angles between 0 and 180 degrees
def set_angle(angle):
    # 0–180 → duty cycle
    duty = int((angle / 180) * 5000 + 2500)
    servo.duty_cycle = duty

while True:
    # forward
    for i in range(10, 170):
        set_angle(i)
        time.sleep(0.01)

    # backward
    for i in range(170, 10, -1):
        set_angle(i)
        time.sleep(0.01)