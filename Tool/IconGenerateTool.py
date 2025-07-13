from PIL import Image, ImageDraw, ImageFont
import os

# Create output directory
output_dir = "../icons"
os.makedirs(output_dir, exist_ok=True)

# Define icon properties
icon_size = (128, 128)
background_color = "#2e2f38"  # background like the image
circle_color = "#1db954"  # Spotify green
icon_color = "white"

# Placeholder icon generator
def create_icon(name, draw_func):
    img = Image.new("RGBA", icon_size, background_color)
    draw = ImageDraw.Draw(img)
    draw_func(draw)
    img.save(f"{output_dir}/{name}.png")

# 1. Shuffle Icon (2 crossing arrows)
def draw_shuffle(draw):
    w, h = icon_size
    draw.line([(20, 30), (108, 30)], fill=icon_color, width=6)
    draw.line([(108, 30), (95, 18)], fill=icon_color, width=6)
    draw.line([(108, 30), (95, 42)], fill=icon_color, width=6)
    draw.line([(20, 98), (108, 98)], fill=icon_color, width=6)
    draw.line([(108, 98), (95, 86)], fill=icon_color, width=6)
    draw.line([(108, 98), (95, 110)], fill=icon_color, width=6)

# 2. Previous Icon
def draw_previous(draw):
    draw.polygon([(90, 30), (90, 98), (40, 64)], fill=icon_color)
    draw.rectangle([(25, 30), (35, 98)], fill=icon_color)

# 3. Pause Icon inside green circle
def draw_pause(draw):
    draw.ellipse([(0, 0), icon_size], fill=circle_color)
    draw.rectangle([(40, 30), (52, 98)], fill=icon_color)
    draw.rectangle([(76, 30), (88, 98)], fill=icon_color)

# 4. Next Icon
def draw_next(draw):
    draw.polygon([(38, 30), (38, 98), (88, 64)], fill=icon_color)
    draw.rectangle([(93, 30), (103, 98)], fill=icon_color)

# 5. Repeat Icon (looping arrows)
def draw_repeat(draw):
    draw.arc([(20, 20), (108, 108)], start=0, end=270, fill=icon_color, width=6)
    draw.line([(108, 64), (108, 34)], fill=icon_color, width=6)
    draw.line([(108, 34), (88, 34)], fill=icon_color, width=6)
    draw.polygon([(88, 20), (88, 48), (70, 34)], fill=icon_color)

# Generate all icons
create_icon("shuffle", draw_shuffle)
create_icon("previous", draw_previous)
create_icon("pause", draw_pause)
create_icon("next", draw_next)
create_icon("repeat", draw_repeat)

output_dir
