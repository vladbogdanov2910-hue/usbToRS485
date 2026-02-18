import tkinter as tk
from tkinter import filedialog, messagebox
import subprocess

def browse_file():
    file_path = filedialog.askopenfilename(filetypes=[("HEX files", "*.hex")])
    if file_path:
        file_entry.delete(0, tk.END)
        file_entry.insert(0, file_path)

def run_command():
    file_path = file_entry.get()
    if not file_path:
        messagebox.showerror("Error", "Please select a HEX file.")
        return

    command = [
        r".\openocd\bin\openocd.exe",
        "-f", "stlink-v2.cfg",
        "-f", "mdr32f9q2i.cfg",
        "-c", "init",
        "-c", "reset halt",
        "-c", f"flash write_image erase {file_path}",
        "-c", f"flash verify_image {file_path}",
        "-c", "reset",
        "-c", "shutdown"
    ]

    try:
        result = subprocess.run(command, capture_output=True, text=True, check=True)
        output_text.insert(tk.END, result.stdout)
        output_text.insert(tk.END, result.stderr)
        messagebox.showinfo("Success", "Command executed successfully.")
    except subprocess.CalledProcessError as e:
        output_text.insert(tk.END, e.stdout)
        output_text.insert(tk.END, e.stderr)
        messagebox.showerror("Error", f"Command failed with error: {e}")

# Create the main window
root = tk.Tk()
root.title("OpenOCD HEX Flasher")

# Create and place the file entry and browse button
file_label = tk.Label(root, text="Select HEX file:")
file_label.pack(pady=5)

file_entry = tk.Entry(root, width=90)
file_entry.pack(pady=5)

# Create a frame to hold the buttons
button_frame = tk.Frame(root)
button_frame.pack(pady=5)

browse_button = tk.Button(button_frame, text="Browse", command=browse_file)
browse_button.pack(side=tk.LEFT, padx=5)

run_button = tk.Button(button_frame, text="Run Command", command=run_command)
run_button.pack(side=tk.LEFT, padx=5)

# Create and place the output text area
output_label = tk.Label(root, text="Output:")
output_label.pack(pady=5)

output_text = tk.Text(root, height=20, width=80)
output_text.pack(pady=5)

# Start the main loop
root.mainloop()