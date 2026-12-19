# 模拟抖音评论系统

使用 C 语言多叉树实现树形评论系统。每个主评论是一棵树的根节点，回复作为子节点动态扩展。

## 功能

- 添加主评论；
- 对任意评论添加回复；
- 限制最大嵌套深度为 3 层回复；
- 使用前序遍历按层级显示所有评论；
- 按评论 ID 或作者查找；
- 删除评论并级联删除全部子回复；
- 给评论点赞；
- 统计主评论数、总评论数、平均回复数和最大评论层数；
- 使用后序遍历函数展示树的删除思路；
- 退出时释放全部动态分配的内存。

## 编译

```powershell
cd comments
gcc comment_system.c -o comment_system.exe -Wall -Wextra -Wpedantic
```

## 运行

```powershell
.\comment_system.exe
```
