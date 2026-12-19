import gc
from machine import UART, Pin
from time import sleep, ticks_ms, ticks_diff

gc.collect()

uart = UART(0, baudrate=115200, tx=Pin(0), rx=Pin(1))

# --- Relay Logic ---
RELAY_PIN = Pin(15, Pin.OUT)
RELAY_PIN.value(0)

LED_GREEN = Pin(13, Pin.OUT)
LED_RED = Pin(14, Pin.OUT)

esp_reset_pin = Pin(19, Pin.IN)

reboot_count = 0

COOLDOWN_MS = 130000

last_reboot_time = 0
in_cooldown = False

REBOOT_DURATION = 10

HB_TIMEOUT_MS = 15000

last_esp_heartbeat = ticks_ms()
esp_heartbeat_started = False

last_waiting_print = ticks_ms()

incoming_buf = ""

GC_INTERVAL_MS = 300000
last_gc_run = ticks_ms()

def set_leds(green, red):

    LED_GREEN.value(green)
    LED_RED.value(red)

def print_reboot_log():

    print("========================================")
    print(f" REBOOT LOG: Total reboots: {reboot_count}")
    print("========================================")

def hardware_reset_esp32():

    global esp_reset_pin

    print("!!! ESP32 silent - HW reset via GP19 !!!")

    esp_reset_pin = Pin(19, Pin.OUT)

    esp_reset_pin.value(0)

    sleep(0.1)

    esp_reset_pin = Pin(19, Pin.IN)

    print("ESP32 reset pulse sent.")

def reboot_router():

    RELAY_PIN.value(1)

    set_leds(0, 1)

    print(f"Router OFF for {REBOOT_DURATION}s...")

    sleep(REBOOT_DURATION)

    RELAY_PIN.value(0)

    set_leds(1, 0)

    print("Router power restored.")



def read_messages():

    global incoming_buf

    messages = []

    if uart.any():

        chunk = uart.read()

        if chunk:

            incoming_buf += chunk.decode('utf-8', 'ignore')

            # BUFFER INCREASED TO 512 SO PICO DOES NOT GO DEAF
            if len(incoming_buf) > 512:

                incoming_buf = ""

            while '\n' in incoming_buf:

                line, incoming_buf = incoming_buf.split('\n', 1)

                line = line.strip()

                if line:

                    messages.append(line)

    return messages

def check_esp32_alive():

    global last_esp_heartbeat, esp_heartbeat_started

    if not esp_heartbeat_started:

        return

    if ticks_diff(ticks_ms(), last_esp_heartbeat) > HB_TIMEOUT_MS:

        hardware_reset_esp32()

        last_esp_heartbeat = ticks_ms()

        esp_heartbeat_started = False

def run_gc_if_due():

    global last_gc_run

    if ticks_diff(ticks_ms(), last_gc_run) >= GC_INTERVAL_MS:

        gc.collect()

        last_gc_run = ticks_ms()

def loop():

    global reboot_count, last_reboot_time, in_cooldown
    global last_esp_heartbeat, esp_heartbeat_started, last_waiting_print

    run_gc_if_due()

    # WAITING STATUS PRINT
    if not esp_heartbeat_started:

        if ticks_diff(ticks_ms(), last_waiting_print) > 5000:

            print("Pico is alive but waiting for ESP32 [H] ping...")

            last_waiting_print = ticks_ms()

    if in_cooldown:

        elapsed = ticks_diff(ticks_ms(), last_reboot_time)

        if elapsed < COOLDOWN_MS:

            for msg in read_messages():

                if msg == "H":

                    print("Heartbeat [H] received -> Replied [P] (In Cooldown)")

                    uart.write(b"P\n")

                    last_esp_heartbeat = ticks_ms()

                    esp_heartbeat_started = True

            check_esp32_alive()

            return

        else:



            in_cooldown = False

            print("Cooldown over. Ready.")

    for msg in read_messages():

        if msg == "H":

            print("Heartbeat [H] received -> Replied [P]")

            uart.write(b"P\n")

            last_esp_heartbeat = ticks_ms()

            esp_heartbeat_started = True

        elif msg == "R":

            print("--- REBOOT COMMAND RECEIVED ---")

            uart.write(b"A\n")

            reboot_count += 1

            print_reboot_log()

            reboot_router()

            last_reboot_time = ticks_ms()

            in_cooldown = True

            print("Cooldown started.")

    check_esp32_alive()

print("--- Pico Ready ---")

set_leds(1, 0)

while True:

    loop()

    sleep(0.01)