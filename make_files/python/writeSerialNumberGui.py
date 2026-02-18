import tkinter as tk
from tkinter import filedialog, messagebox
import sys

def calculate_checksum(line):
    line = line[1:]
    bytes_list = [int(line[i:i+2], 16) for i in range(0, len(line), 2)]
    checksum = sum(bytes_list)
    checksum = (~checksum + 1) & 0xFF
    return f"{checksum:02X}"

def find_and_replace_value(file_name, new_value):
    try:
        with open(file_name, 'r') as file:
            lines = file.readlines()

        for i, line in enumerate(lines):
            if line.startswith(':043000'):
                data = line[9:-3]
                bytes_list = [data[j:j+2] for j in range(0, len(data), 2) if len(data[j:j+2]) == 2]
                my_list = [new_value[j:j+2] for j in range(0, 8, 2)]
                bytes_list[:4] = my_list[::-1]
                new_data = ''.join(bytes_list)
                lines[i] = line[:9] + new_data
                new_checksum = calculate_checksum(lines[i])
                lines[i] = lines[i] + new_checksum + '\n'
                new_file_name = f"{file_name[:-4]}_{new_value}.hex"
                with open(new_file_name, 'w') as file:
                    file.writelines(lines)
                messagebox.showinfo("Success", f"Значение успешно записано {new_value}")
                return

        messagebox.showerror("Error", "Address 0x3000 not found in the file.")

    except FileNotFoundError:
        messagebox.showerror("Error", f"File {file_name} not found.")
    except ValueError as e:
        messagebox.showerror("Error", f"Value error: {e}")
    except Exception as e:
        messagebox.showerror("Error", f"An error occurred: {e}")

def browse_file():
    file_path = filedialog.askopenfilename(filetypes=[("Hex files", "*.hex")])
    file_entry.delete(0, tk.END)
    file_entry.insert(0, file_path)

def submit():
    file_name = file_entry.get()
    new_value = value_entry.get()
    if len(new_value) != 8 or not all(c in '0123456789ABCDEFabcdef' for c in new_value):
        messagebox.showerror("Error", "Значение должно содержать 8 символов в 16-й системе.")
    else:
        find_and_replace_value(file_name, new_value)

# Создание основного окна
root = tk.Tk()
root.title("Hex File Editor")

# Создание и размещение виджетов
file_label = tk.Label(root, text="File Path:")
file_label.grid(row=0, column=0, padx=10, pady=10)

file_entry = tk.Entry(root, width=50)
file_entry.grid(row=0, column=1, padx=10, pady=10)

browse_button = tk.Button(root, text="Browse", command=browse_file)
browse_button.grid(row=0, column=2, padx=10, pady=10)

value_label = tk.Label(root, text="New Value (8 hex digits):")
value_label.grid(row=1, column=0, padx=10, pady=10)

value_entry = tk.Entry(root, width=50)
value_entry.grid(row=1, column=1, padx=10, pady=10)

submit_button = tk.Button(root, text="Submit", command=submit)
submit_button.grid(row=2, column=1, padx=10, pady=10)

# Запуск основного цикла
root.mainloop()

