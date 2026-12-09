#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

// 这是一个辅助函数：去系统里查一下当前进程占用了多少物理内存（RSS）
void print_rss(const char *who) {
    char path[64];
    // 拼接出系统记录当前进程信息的文件路径，例如 /proc/1234/status
    sprintf(path, "/proc/%d/status", getpid()); 
    FILE *f = fopen(path, "r");
    char line[256];
    // 一行一行读取，找到 VmRSS 这一行
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "VmRSS:", 6) == 0) {
            printf("👉 [%s] (PID:%d) 当前占用物理内存(RSS): %s", who, getpid(), line);
            break;
        }
    }
    fclose(f);
}

int main() {
    // 1. 父进程申请 50MB 的大块内存（保证内存变化肉眼可见）
    size_t size = 50 * 1024 * 1024; 
    char *data = malloc(size);
    memset(data, 'A', size); // 写入数据，确保系统真的分配了物理内存

    printf("--- 阶段 1: 父进程准备完毕 ---\n");
    print_rss("父进程");

    // 2. 召唤分身！创建子进程
    pid_t pid = fork();

    if (pid == 0) {
        // ======== 下面是子进程的代码 ========
        printf("\n--- 阶段 2: 子进程刚创建（只读） ---\n");
        print_rss("子进程(只读)");
        // 此时子进程只是继承了父进程的页表，没有触发写操作

        printf("\n--- 阶段 3: 子进程开始大量写入数据 ---\n");
        // 子进程尝试修改数据！这会触发写时复制 (COW)
        // 我们修改所有的内存页（每 4KB 改一个字节）
        for(int i = 0; i < size; i += 4096) {
            data[i] = 'B';
        }
        print_rss("子进程(写入后)");
        _exit(0); // 子进程结束
    } else {
        // ======== 下面是父进程的代码 ========
        wait(NULL); // 父进程在这里挂起，等子进程执行完毕
        printf("\n--- 阶段 4: 子进程已结束，父进程再看自己 ---\n");
        print_rss("父进程");
    }

    free(data);
    return 0;
}
