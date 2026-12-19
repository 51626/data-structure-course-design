# 数据结构课程设计

本仓库包含两个 C 语言课程设计项目。

## 目录

```text
comments/
└── comment_system.c
music-play/
└── music_player.c
```

## 项目一：C 语言音乐播放器

- 歌曲添加、删除、修改、查询、显示和按名称排序；
- 将歌曲加入播放队列、显示队列、清空队列和随机打乱队列；
- 从播放队列播放下一首歌曲并记录播放历史；
- 从歌曲列表中随机选择歌曲播放并记录播放历史；
- 查看播放历史；
- 退出时释放链表、队列和栈占用的动态内存。

编译与运行：

```powershell
cd music-play
gcc music_player.c -o music_player.exe -Wall -Wextra -Wpedantic
.\music_player.exe
```

## 项目二：模拟抖音评论系统

- 使用多叉树管理主评论和嵌套回复；
- 支持最大 3 层回复深度；
- 支持树形显示、按 ID/作者查找、级联删除、点赞和统计；
- 退出时递归释放全部节点及其动态数组。

编译与运行：

```powershell
cd comments
gcc comment_system.c -o comment_system.exe -Wall -Wextra -Wpedantic
.\comment_system.exe
```
