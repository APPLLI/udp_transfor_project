#!/usr/bin/env python3
"""
简单的测试图片生成脚本
生成一个测试用的图片文件用于测试UDP传输
"""

from PIL import Image, ImageDraw, ImageFont
import sys
from pathlib import Path


def create_test_image(filename="test_image.jpg", width=800, height=600):
    img = Image.new('RGB', (width, height), color=(73, 109, 137))
    
    draw = ImageDraw.Draw(img)
    
    text = "UDP Image Transfer Test"
    draw.text((width//2-150, height//2-20), text, fill=(255, 255, 0))
    
    info_text = f"Size: {width}x{height}"
    draw.text((width//2-80, height//2+20), info_text, fill=(255, 255, 255))
    
    for i in range(0, width, 50):
        draw.line([(i, 0), (i, height)], fill=(100, 100, 100), width=1)
    for i in range(0, height, 50):
        draw.line([(0, i), (width, i)], fill=(100, 100, 100), width=1)
    
    img.save(filename)
    print(f"测试图片已生成: {filename}")
    print(f"文件大小: {Path(filename).stat().st_size} 字节")
    return filename


if __name__ == "__main__":
    filename = sys.argv[1] if len(sys.argv) > 1 else "test_image.jpg"
    create_test_image(filename)
