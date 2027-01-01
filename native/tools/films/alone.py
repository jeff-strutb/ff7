"""One heavy program at a time. alone(name) waits until no other of them runs, and ends this one if the Mac runs short of memory."""
import fcntl, os, subprocess, threading, time
from pathlib import Path
LOCK = Path(__file__).resolve().parent/'heavy.lock'; held = None
def level(): return int(subprocess.run(['/usr/sbin/sysctl','-n','kern.memorystatus_level'],capture_output=True,text=True).stdout)
def alone(name, least=20):
    global held
    held = open(LOCK, 'a+')
    try: fcntl.flock(held, fcntl.LOCK_EX|fcntl.LOCK_NB)
    except BlockingIOError: print(name, 'waits for the other to end', flush=True); fcntl.flock(held, fcntl.LOCK_EX)
    print(name, 'runs alone, memory free', level(), '%', flush=True)
    def watch():
        low = 0
        while True:
            time.sleep(1); low = low+1 if level() < least else 0
            if low >= 3: print(name, 'ended: the Mac is short of memory', flush=True); os._exit(9)
    threading.Thread(target=watch, daemon=True).start()
