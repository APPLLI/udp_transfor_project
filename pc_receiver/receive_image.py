#!/usr/bin/env python3
"""
UDP图片接收端 - 电脑端上位机
接收来自树莓派的UDP图片数据包并重组保存
"""

import socket
import struct
import sys
from pathlib import Path


class ImageReceiver:
    def __init__(self, port=8080, output_dir="received_images"):
        self.port = port
        self.output_dir = Path(output_dir)
        self.output_dir.mkdir(exist_ok=True)
        
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.sock.bind(('0.0.0.0', port))
        
        self.received_packets = {}
        self.total_packets = 0
        self.current_seq = 0
        
    def receive_image(self):
        print(f"等待接收图片数据... (监听端口: {self.port})")
        print("按 Ctrl+C 停止接收\n")
        
        try:
            while True:
                data, addr = self.sock.recvfrom(2048)
                
                if len(data) < 8:
                    continue
                
                seq_num, total_packets = struct.unpack('!II', data[:8])
                payload = data[8:]
                
                self.total_packets = total_packets
                
                if seq_num not in self.received_packets:
                    self.received_packets[seq_num] = payload
                    
                    progress = len(self.received_packets) / total_packets * 100
                    print(f"\r接收进度: {len(self.received_packets)}/{total_packets} "
                          f"({progress:.1f}%) - 来自 {addr[0]}:{addr[1]}", end='')
                    
                    if len(self.received_packets) == total_packets:
                        print("\n\n✅ 所有数据包接收完成！")
                        return self._save_image()
                        
        except KeyboardInterrupt:
            print("\n\n接收被用户中断")
            if self.received_packets:
                print(f"已接收 {len(self.received_packets)}/{self.total_packets} 个包")
                return self._save_image(partial=True)
            return None
            
    def _save_image(self, partial=False):
        if not self.received_packets:
            return None
            
        image_data = b''
        for i in range(self.total_packets):
            if i in self.received_packets:
                image_data += self.received_packets[i]
            else:
                print(f"警告: 缺失包 {i}")
                break
        
        from datetime import datetime
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        suffix = "_partial" if partial else ""
        filename = self.output_dir / f"image_{timestamp}{suffix}.jpg"
        
        with open(filename, 'wb') as f:
            f.write(image_data)
        
        print(f"图片已保存: {filename}")
        print(f"文件大小: {len(image_data)} 字节")
        
        self._reset()
        return filename
        
    def _reset(self):
        self.received_packets = {}
        self.total_packets = 0
        
    def close(self):
        self.sock.close()


def main():
    port = 8080
    
    if len(sys.argv) > 1:
        try:
            port = int(sys.argv[1])
        except ValueError:
            print(f"无效的端口号: {sys.argv[1]}")
            sys.exit(1)
    
    print("=" * 50)
    print("UDP图片接收端 - 电脑端上位机")
    print("=" * 50)
    print(f"监听端口: {port}")
    print(f"保存目录: received_images/")
    print("=" * 50)
    print()
    
    receiver = ImageReceiver(port=port)
    
    try:
        while True:
            filename = receiver.receive_image()
            if filename:
                print("\n准备接收下一张图片...\n")
    except KeyboardInterrupt:
        print("\n程序退出")
    finally:
        receiver.close()


if __name__ == "__main__":
    main()
