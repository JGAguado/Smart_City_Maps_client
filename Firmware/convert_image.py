#!/usr/bin/env python3
"""
Image converter for 7-color e-paper display (800x480)
Converts PNG to binary format with 4-bit color encoding

Usage: python convert_image.py <input_png> <output_bin>
Example: python convert_image.py assets/No_Wifi.png assets/no_wifi_image.bin
"""

import sys
from PIL import Image
import struct

# 7-color e-paper color palette
# Each color is represented by a 4-bit value (0-6, plus white)
COLOR_MAP = {
    'BLACK':  0x0,
    'WHITE':  0x1,
    'GREEN':  0x2,
    'BLUE':   0x3,
    'RED':    0x4,
    'YELLOW': 0x5,
    'ORANGE': 0x6
}

# RGB values for each e-paper color (approximate)
EPD_COLORS = {
    (0, 0, 0):       COLOR_MAP['BLACK'],   # Black
    (255, 255, 255): COLOR_MAP['WHITE'],   # White
    (0, 255, 0):     COLOR_MAP['GREEN'],   # Green
    (0, 0, 255):     COLOR_MAP['BLUE'],    # Blue
    (255, 0, 0):     COLOR_MAP['RED'],     # Red
    (255, 255, 0):   COLOR_MAP['YELLOW'],  # Yellow
    (255, 128, 0):   COLOR_MAP['ORANGE']   # Orange
}

def rgb_to_epd_color(r, g, b):
    """Convert RGB color to nearest e-paper color"""
    # Find the closest color in the palette
    min_dist = float('inf')
    closest_color = COLOR_MAP['WHITE']
    
    for (er, eg, eb), color_code in EPD_COLORS.items():
        dist = (r - er)**2 + (g - eg)**2 + (b - eb)**2
        if dist < min_dist:
            min_dist = dist
            closest_color = color_code
    
    return closest_color

def convert_image_to_bin(input_path, output_path):
    """Convert PNG image to binary format for e-paper display"""
    print(f"Loading image: {input_path}")
    
    try:
        # Open and convert image to RGB
        img = Image.open(input_path)
        img = img.convert('RGB')
        
        # Resize to display dimensions if needed
        target_width = 800
        target_height = 480
        
        if img.size != (target_width, target_height):
            print(f"Resizing image from {img.size} to {target_width}x{target_height}")
            img = img.resize((target_width, target_height), Image.LANCZOS)
        
        print(f"Processing image ({target_width}x{target_height})...")
        
        # Convert to e-paper color format
        # Format: 2 pixels per byte (4 bits each)
        output_data = bytearray()
        
        for y in range(target_height):
            for x in range(0, target_width, 2):
                # Get first pixel
                r1, g1, b1 = img.getpixel((x, y))
                color1 = rgb_to_epd_color(r1, g1, b1)
                
                # Get second pixel (if exists)
                if x + 1 < target_width:
                    r2, g2, b2 = img.getpixel((x + 1, y))
                    color2 = rgb_to_epd_color(r2, g2, b2)
                else:
                    color2 = COLOR_MAP['WHITE']
                
                # Pack two 4-bit colors into one byte
                # High nibble = first pixel, low nibble = second pixel
                byte_value = (color1 << 4) | color2
                output_data.append(byte_value)
            
            # Progress indicator
            if (y + 1) % 50 == 0:
                progress = (y + 1) / target_height * 100
                print(f"Progress: {progress:.1f}%")
        
        # Write binary data
        print(f"Writing binary data to: {output_path}")
        with open(output_path, 'wb') as f:
            f.write(output_data)
        
        print(f"Success! Generated {len(output_data)} bytes")
        print(f"Expected size: {target_width * target_height // 2} bytes")
        
        # Generate C header file for embedding
        header_path = output_path.replace('.bin', '.h')
        generate_header(output_data, header_path)
        
    except Exception as e:
        print(f"Error: {e}")
        return False
    
    return True

def generate_header(data, header_path):
    """Generate C header file for embedding image in firmware"""
    print(f"Generating C header file: {header_path}")
    
    var_name = "no_wifi_image"
    
    with open(header_path, 'w') as f:
        f.write("// Auto-generated image data for 7-color e-paper display\n")
        f.write("// Image size: 800x480 pixels\n")
        f.write(f"// Data size: {len(data)} bytes\n")
        f.write("// Format: 2 pixels per byte (4-bit color encoding)\n\n")
        f.write("#ifndef NO_WIFI_IMAGE_H\n")
        f.write("#define NO_WIFI_IMAGE_H\n\n")
        f.write("#include <Arduino.h>\n\n")
        f.write(f"const size_t {var_name}_size = {len(data)};\n\n")
        f.write(f"const uint8_t {var_name}[] PROGMEM = {{\n")
        
        # Write data in rows of 16 bytes
        for i in range(0, len(data), 16):
            f.write("    ")
            chunk = data[i:i+16]
            f.write(", ".join(f"0x{b:02X}" for b in chunk))
            if i + 16 < len(data):
                f.write(",")
            f.write("\n")
        
        f.write("};\n\n")
        f.write("#endif // NO_WIFI_IMAGE_H\n")
    
    print(f"Header file generated successfully!")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python convert_image.py <input_png> <output_bin>")
        print("Example: python convert_image.py assets/No_Wifi.png assets/no_wifi_image.bin")
        sys.exit(1)
    
    input_file = sys.argv[1]
    output_file = sys.argv[2]
    
    if convert_image_to_bin(input_file, output_file):
        print("\nConversion complete!")
        print("The .h file can be included in your firmware project.")
    else:
        print("\nConversion failed!")
        sys.exit(1)
