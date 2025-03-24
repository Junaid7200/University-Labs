import os

def child():
    print(f"Hello from child process with PID: {os.getpid()}")

def parent():
    print(f"Hello from parent process with PID: {os.getpid()}")
    pid = os.fork()
    
    if pid == 0:
        # This is the child process
        child()
    else:
        # This is the parent process
        parent()

if __name__ == "__main__":
    parent()
