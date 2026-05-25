#include <stdio.h>      // printf, fprintf, stderr
#include <stdlib.h>     // EXIT_FAILURE
#include <string.h>     // strcmp
#include <signal.h>     // signal, SIGINT
#include "raw_socket.h" // raw_socket_init, raw_recv, raw_socket_close
#include "eth.h"        // eth_handle
#include "arp.h"        // arp_init
#include "config.h"     // IF_NAME, MTU
#include "send_image.h" // send_image

// 全局运行标志，用于主循环退出控制
volatile int running = 1;

/**
 * SIGINT 信号处理函数
 * 当用户按下 Ctrl+C 时，设置 running = 0 使主循环结束
 */
static void sigint_handler(int sig) {
    (void)sig;   // 避免未使用参数警告
    running = 0;
}

/**
 * 程序入口
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return 程序退出码
 */
int main(int argc, char *argv[]) {
    /*
     * 阶段1：初始化硬件抽象层
     * 创建 AF_PACKET 原始套接字并绑定到指定的网络接口
     * 成功返回 0，失败返回 -1
     */
    if (raw_socket_init(IF_NAME) < 0) {
        fprintf(stderr, "Failed to initialize raw socket on %s\n", IF_NAME);
        return EXIT_FAILURE;
    }

    /*
     * 阶段2：初始化 ARP 模块
     * 清空 ARP 缓存表与待发送队列，为地址解析做准备
     */
    arp_init();

    /*
     * 阶段3：注册信号处理函数
     * 捕获 SIGINT 信号（Ctrl+C），实现安全退出
     */
    signal(SIGINT, sigint_handler);

    /*
     * 阶段4（可选）：命令行发送图片
     * 用法：./my_stack send <图片文件名> <目标IP地址>
     * 例如：./my_stack send photo.jpg 192.168.0.20
     */
    if (argc == 4 && strcmp(argv[1], "send") == 0) {
        const char *filename  = argv[2];
        const char *dst_ip_str = argv[3];
        uint16_t    dst_port   = 8080;  // 目标端口，可根据需要修改

        // 调用图片分片发送函数，内部通过 UDP 发送数据
        send_image(filename, dst_ip_str, dst_port);

        // 发送完成后继续进入主循环，以便接收可能的回复或服务请求
    }

    // 用于接收链路层原始帧的缓冲区，大小为 MTU
    uint8_t buffer[MTU];
    printf("Protocol stack running on %s...\n", IF_NAME);

    /*
     * 阶段5：主接收循环
     * 持续从网卡接收以太网帧，并提交给协议栈处理
     */
    while (running) {
        // raw_recv 阻塞等待收到一个帧，返回帧的字节数
        int len = raw_recv(buffer, sizeof(buffer));
        if (len < 0) {
            // 接收出错（例如被信号中断），继续尝试下一次接收
            continue;
        }
        if (len > 0) {
            // 将收到的帧交给以太网层解析，逐层分发至上层协议
            eth_handle(buffer, len);
        }
        // 此处可增加 ARP 表定时老化等后台任务（本实现省略）
    }

    /*
     * 阶段6：清理资源
     * 关闭原始套接字，释放系统资源
     */
    raw_socket_close();
    printf("Protocol stack stopped.\n");
    return 0;
}