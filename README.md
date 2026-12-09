# Linux 并发与系统编程实践 (linux-concurrent)

本项目用于记录和沉淀 Linux 系统底层、进程/线程并发、IO 模型及网络编程的实践代码。

## 📂 目录结构
- `src/process/`: 进程管理与内存管理相关实验
- `src/thread/`: 线程控制、锁与条件变量 (待补充)
- `src/thread_pool/`: 线程池实现 (待补充)

## 🚀 编译与运行
所有代码均提供独立编译方式，确保环境干净可复现。

### 1. 进程写时复制 (COW) 实验
代码路径：`src/process/cow_test.c`
功能说明：验证 `fork()` 之后父子进程的地址空间隔离，并通过读取 `/proc/<pid>/status` 观察写操作触发 COW 后的 RSS 内存变化。

编译：
`gcc src/process/cow_test.c -o src/process/cow_test`
运行：
`./src/process/cow_test`
