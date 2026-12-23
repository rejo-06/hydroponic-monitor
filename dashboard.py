import glob
import re
import threading
import time
import tkinter as tk

import serial

BAUD = 38400


FULL_T  = 300   # at or above = FULL
HALF_T  = 200   # at or above = HALF
EMPTY_T = 100   # at or below = EMPTY

state = {"level": None, "last": 0.0}


def find_port():
    ports = glob.glob("/dev/ttyUSB*") + glob.glob("/dev/ttyACM*")
    return ports[0] if ports else None


def reader():
    """Background thread: reads 'Sensor reading: N' lines from the WaziDev."""
    while True:
        port = find_port()
        if not port:
            time.sleep(2)
            continue
        try:
            with serial.Serial(port, BAUD, timeout=2) as ser:
                while True:
                    line = ser.readline().decode(errors="ignore")
                    m = re.search(r"Sensor reading:\s*(\d+)", line)
                    if m:
                        state["level"] = int(m.group(1))
                        state["last"] = time.time()
        except (serial.SerialException, OSError):
            time.sleep(2)


def get_stage(level):
    if level >= FULL_T:
        return "FULL", "#2e7d32"
    if level >= HALF_T:
        return "HALF", "#f9a825"
    if level > EMPTY_T:
        return "LOW - REFILL SOON", "#e65100"
    return "EMPTY - REFILL NOW", "#c62828"


root = tk.Tk()
root.title("Water Tank Monitor")
root.attributes("-fullscreen", True)
root.configure(bg="black")

title = tk.Label(root, text="WATER TANK", font=("Helvetica", 28, "bold"),
                 fg="white", bg="black")
title.pack(pady=(20, 5))

status = tk.Label(root, text="Waiting for sensor...",
                  font=("Helvetica", 44, "bold"), fg="white", bg="black")
status.pack(pady=10)

reading = tk.Label(root, text="", font=("Helvetica", 26),
                   fg="white", bg="black")
reading.pack(pady=5)

bar = tk.Canvas(root, width=600, height=60, bg="#222222", highlightthickness=0)
bar.pack(pady=20)

tk.Button(root, text="Exit", font=("Helvetica", 18),
          command=root.destroy).pack(side="bottom", pady=15)
root.bind("<Escape>", lambda e: root.destroy())

flash = False


def update():
    global flash
    level = state["level"]
    fresh = (time.time() - state["last"]) < 5

    if level is None or not fresh:
        bg, text, detail, pct = "black", "No sensor data", "Check the USB cable", 0
    else:
        text, bg = get_stage(level)
        pct = max(0, min(100, int(level / FULL_T * 100)))
        detail = f"Reading: {level}  (about {pct}%)"
        # Flash the screen when empty
        if level <= EMPTY_T:
            flash = not flash
            if flash:
                bg = "black"

    for w in (root, title, status, reading):
        w.configure(bg=bg)
    status.config(text=text)
    reading.config(text=detail)

    bar.delete("all")
    bar.create_rectangle(0, 0, 600 * pct / 100, 60, fill="#4fc3f7", width=0)
    bar.create_rectangle(0, 0, 599, 59, outline="white", width=2)

    root.after(500, update)


threading.Thread(target=reader, daemon=True).start()
update()
root.mainloop()