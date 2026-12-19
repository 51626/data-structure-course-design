# 数据结构课程设计：C 语言音乐播放器

本项目实现一个命令行音乐播放器，使用：

- 单链表管理歌曲列表；
- 队列管理播放列表；
- 栈记录播放历史。

## 目录

```text
music-play/
└── music_player.c
```

## 功能

- 歌曲添加、删除、修改、查询、显示和按名称排序；
- 将歌曲加入播放队列、显示队列、清空队列和随机打乱队列；
- 从播放队列播放下一首歌曲并记录播放历史；
- 从歌曲列表中随机选择歌曲播放并记录播放历史；
- 查看播放历史；
- 退出时释放链表、队列和栈占用的动态内存。

## 编译

Windows 下使用 MinGW/GCC：

```powershell
cd music-play
gcc music_player.c -o music_player.exe -fexec-charset=GBK -Wall -Wextra -Wpedantic
```

如果终端和编译器均使用 UTF-8，可使用：

```powershell
gcc music_player.c -o music_player.exe -Wall -Wextra -Wpedantic
```

## 运行

```powershell
.\music_player.exe
```
