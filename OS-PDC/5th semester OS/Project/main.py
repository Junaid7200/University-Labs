import tkinter as tk
from tkinter import scrolledtext
import subprocess

# Function to run a C program (your custom shell)
def run_command():
    # Run your C shell program and capture output
    process = subprocess.Popen(["./shell"], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    output, error = process.communicate()

    # Insert the output into the text area (the "terminal")
    terminal_output.insert(tk.END, output)
    if error:
        terminal_output.insert(tk.END, error)

# Create the main Tkinter window
window = tk.Tk()
window.title("My Custom OS Interface")
window.geometry("600x400")

# Welcome message or menu options
welcome_label = tk.Label(window, text="Welcome to My Custom OS", font=("Helvetica", 16))
welcome_label.pack(pady=10)

# System Information display (you can fetch this info from C if needed)
system_info_label = tk.Label(window, text="System Info: CPU Cores, Memory, etc.", font=("Helvetica", 12))
system_info_label.pack(pady=10)

# Create a scrolled text widget to act as the terminal output
terminal_output = scrolledtext.ScrolledText(window, height=10, width=70)
terminal_output.pack(pady=10)

# Button to trigger the C-based shell program
run_button = tk.Button(window, text="Run Terminal", command=run_command)
run_button.pack(pady=10)

# Start the Tkinter event loop
window.mainloop()
