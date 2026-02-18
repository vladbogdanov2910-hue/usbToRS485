import sys

def calculate_checksum(line):
    #print("Calculating checksum for line:", line)  # Отладочный вывод
    line = line[1:]
    bytes_list = [int(line[i:i+2], 16) for i in range(0, len(line), 2)]
    print(f" bl = {bytes_list}")
    checksum = sum(bytes_list)
    checksum = (~checksum + 1) & 0xFF
    #print("Calculated checksum:", f"{checksum:02X}")  # Отладочный вывод
    return (f"{checksum:02X}")

def find_and_replace_value(file_name, new_value):
    try:
        with open(file_name, 'r') as file:
            lines = file.readlines()
        #print("Read lines from file:", lines)  # Отладочный вывод

        for i, line in enumerate(lines):
            #print(f"Processing line {i}: {line.strip()}")  # Отладочный вывод
            
            if line.startswith(':043000'):
                data = line[9:-3]
                #print("Original data from line:", data)  # Отладочный вывод
                
                bytes_list = [data[j:j+2] for j in range(0, len(data), 2) if len(data[j:j+2]) == 2]
                #print(f"Bytes list after split: {bytes_list}")  # Отладочный вывод
                
                
                #print(f"Original bytes: {bytes_list}")
                my_list = [new_value[j:j+2] for j in range(0, 8, 2)]
                bytes_list[:4] = my_list[::-1]
                #print(f"Modified bytes: {bytes_list}")
                
                new_data = ''.join(bytes_list)
                #print(f"new_data = {new_data}")
                
                # without crc
                lines[i] = line[:9] + new_data 
                #print(f"lines[i]: {lines[i]}")
                
                
                new_checksum = calculate_checksum(lines[i])
                lines[i] = lines[i] + new_checksum + '\n'
                #print("Updated line with new checksum:", lines[i])  # Отладочный вывод
               
                new_file_name = f"{file_name[:-4]}_{new_value}.hex"
                with open(new_file_name, 'w') as file:
                    file.writelines(lines)

                print(f"Value at address 0x3000 has been changed to {new_value}")
                
                return
                
                
        print("Address 0x3000 not found in the file.")

    except FileNotFoundError:
        print(f"File {file_name} not found.")
    except ValueError as e:
        print(f"Value error: {e}")
    except Exception as e:
        print(f"An error occurred: {e}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python script.py <file_name> <new_value>")
    else:
        file_name = sys.argv[1]
        new_value = sys.argv[2]
        if len(new_value) != 8 or not all(c in '0123456789ABCDEFabcdef' for c in new_value):
            print("New value must be an 8-digit hexadecimal number.")
        else:
            find_and_replace_value(file_name, new_value)

