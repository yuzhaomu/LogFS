# LogFS
LogFS 是一个可移植的日志结构文件系统（Log-Structured File System）实现：所有文件数据与元数据的更新都顺序追加到日志尾部，以 checkpoint 作为崩溃恢复点，以段（segment）为单位回收空间。项目完全运行在宿主机用户态，只通过 BlockDevice 抽象读写镜像文件或内存，不触碰真实磁盘；内置确定性故障注入与可复现的 benchmark，用来验证崩溃一致性并量化设计取舍。
