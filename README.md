# LogFS

**一个用 C++ 从零实现的用户态日志结构文件系统**

LogFS 是一个可移植的日志结构文件系统（Log-Structured File System）实现：所有文件数据与元数据的更新都顺序追加到日志尾部，以 checkpoint 作为崩溃恢复点，以段（segment）为单位回收空间。项目完全运行在宿主机用户态，只通过 `BlockDevice` 抽象读写镜像文件或内存，不触碰真实磁盘；内置确定性故障注入与可复现的 benchmark，用来验证崩溃一致性并量化设计取舍。

> 状态：开发中（2026-12-22 启动，2027-02-15 初版冻结）。路线图与里程碑见 [PLAN.md](./PLAN.md)。

---

## 它是什么

传统文件系统（如 ext2 一类的原地更新设计）在修改文件时会原地覆写数据块和元数据：一次小改动可能要更新 inode、位图、目录项等多个位置，随机写多，且崩溃后容易留下不一致的元数据。

LogFS 采用日志结构思路：

- **顺序追加写**：文件数据和元数据都先进入内存缓冲，再成批顺序追加到日志尾部，把随机写变成顺序写。
- **checkpoint**：以双副本 + 版本号 + 校验和的 checkpoint region 作为一致恢复点；恢复时选取最新有效副本。
- **段回收**：以 segment 为空间回收单元，依据段摘要计算活跃度，把仍存活的数据迁移到新段后回收旧段，控制写放大。
- **崩溃一致性**：通过确定性故障注入模拟写前崩溃、写一半、丢 flush、乱序落盘、写 checkpoint 中途崩溃，验证恢复后文件系统不变量成立、已提交数据可读。

## 核心特性（规划范围）

- `BlockDevice` 抽象：内存镜像、镜像文件；后续可选适配 FUSE 演示层
- 磁盘布局：superblock / segment / inode / inode map / checkpoint region
- 全部写路径走日志尾：create / read / write / unlink
- checkpoint 双副本、版本号与校验和，恢复时自动选最新有效副本
- 一致性校验器：检查 inode、段摘要、空闲段表等元数据自洽
- `FaultyBlockDevice`：确定性崩溃 / 撕裂写 / 乱序落盘注入
- Benchmark：写放大、吞吐、恢复时间、GC 开销，以及参数扫描对比

## 架构（草案）

```
        文件系统 API (create / read / write / unlink)
                          │
                          ▼
   ┌──────────────────────────────────────────────┐
   │                  LogFS core                  │
   │  inode 管理 · inode map · 段管理与段摘要        │
   │  写缓冲 · checkpoint · 恢复 · 段回收 (GC)       │
   └──────────────────────────────────────────────┘
                          │  read / write / flush
                          ▼
                  BlockDevice 抽象接口
              ┌───────────┼───────────┐
              ▼           ▼           ▼
          内存镜像     镜像文件     (stretch) FUSE
```

## 设计目标

- **正确性优先**：崩溃后总能恢复到一个一致状态；每个元数据不变量都有校验器检查。
- **可测试**：核心逻辑只依赖 `BlockDevice`，可在内存镜像上做快速单元测试与故障注入。
- **可量化**：benchmark 给出写放大、恢复时间、GC 开销等指标，并说明口径与边界。
- **安全**：用户态、普通权限运行，只操作镜像文件，不碰 `/dev/`、不挂载真实设备。

## 项目状态

| 阶段 | 状态 |
|---|---|
| 需求与范围定义 | 完成（[PLAN.md](./PLAN.md)） |
| BlockDevice + 测试骨架 | 进行中 |
| 磁盘布局与最小可跑文件系统 | 待开始 |
| checkpoint / 恢复 / 故障注入 | 待开始 |
| 段回收与 benchmark | 待开始 |
| 文档、CI、演示 | 待开始 |

## 文档

- [PLAN.md](./PLAN.md)：项目定义、范围、里程碑、面试复盘清单
- `DESIGN.md`：磁盘布局与恢复协议设计（即将补充）

## 构建

构建方式将在 W1 工程骨架完成后补充（CMake + gtest + GitHub Actions）。

---

## About (English)

LogFS is a from-scratch, userspace log-structured file system written in C++17. All file and metadata updates are appended sequentially to a log; consistency is anchored by double-buffered checkpoints with version numbers and checksums; space is reclaimed through segment cleaning. The project includes a `BlockDevice` abstraction (in-memory and image-file backends), deterministic crash-fault injection, a consistency checker, and reproducible benchmarks. It runs entirely in userspace on Linux and never touches raw block devices.
