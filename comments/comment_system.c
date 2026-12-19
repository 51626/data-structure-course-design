#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONTENT_LEN 512
#define MAX_AUTHOR_LEN 64
#define MAX_DEPTH 3
#define INIT_CHILDREN_CAPACITY 4
#define MAX_AUTHOR_RESULTS 1000

typedef struct CommentNode {
    int id;
    char content[MAX_CONTENT_LEN];
    char author[MAX_AUTHOR_LEN];
    time_t timestamp;
    int likeCount;

    struct CommentNode* parent;
    struct CommentNode** children;
    int childCount;
    int childCapacity;
    int depth;
} CommentNode;

typedef struct {
    CommentNode** rootComments;
    int rootCount;
    int rootCapacity;
    int nextId;
} CommentSystem;

static void removeNewline(char* text) {
    size_t length;

    if (text == NULL) {
        return;
    }

    length = strlen(text);
    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        text[length - 1] = '\0';
        length--;
    }
}

static int readLine(const char* prompt, char* buffer, size_t bufferSize) {
    int ch;

    if (buffer == NULL || bufferSize == 0) {
        return 0;
    }

    if (prompt != NULL) {
        fputs(prompt, stdout);
    }

    if (fgets(buffer, (int)bufferSize, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    removeNewline(buffer);
    return 1;
}

static int readInt(const char* prompt, int* value) {
    char line[64];
    char* start;
    char* end;
    long parsed;

    if (value == NULL) {
        return 0;
    }

    while (1) {
        if (!readLine(prompt, line, sizeof(line))) {
            return 0;
        }

        start = line;
        while (*start == ' ' || *start == '\t') {
            start++;
        }

        if (*start == '\0') {
            puts("输入不能为空，请重新输入！");
            continue;
        }

        parsed = strtol(start, &end, 10);
        if (end == start) {
            puts("请输入有效的整数！");
            continue;
        }

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (*end != '\0' || parsed < INT_MIN || parsed > INT_MAX) {
            puts("请输入有效的整数！");
            continue;
        }

        *value = (int)parsed;
        return 1;
    }
}

static int isBlank(const char* text) {
    if (text == NULL) {
        return 1;
    }

    while (*text != '\0') {
        if (*text != ' ' && *text != '\t' && *text != '\r' && *text != '\n') {
            return 0;
        }
        text++;
    }

    return 1;
}

static void freeSingleNode(CommentNode* node) {
    if (node == NULL) {
        return;
    }

    free(node->children);
    free(node);
}

/* ---------- 多叉树基本操作 ---------- */

CommentNode* createCommentNode(int id, const char* content, const char* author) {
    CommentNode* node;

    if (content == NULL || author == NULL) {
        return NULL;
    }

    node = (CommentNode*)malloc(sizeof(CommentNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }

    node->id = id;
    snprintf(node->content, sizeof(node->content), "%s", content);
    snprintf(node->author, sizeof(node->author), "%s", author);
    node->timestamp = time(NULL);
    node->likeCount = 0;

    node->parent = NULL;
    node->children = NULL;
    node->childCount = 0;
    node->childCapacity = 0;
    node->depth = 0;

    return node;
}

void initCommentSystem(CommentSystem* system) {
    if (system == NULL) {
        return;
    }

    system->rootComments = NULL;
    system->rootCount = 0;
    system->rootCapacity = 0;
    system->nextId = 1;
}

int addRootComment(CommentSystem* system, CommentNode* comment) {
    CommentNode** newRoots;
    int newCapacity;

    if (system == NULL || comment == NULL) {
        return 0;
    }

    if (system->rootCount >= system->rootCapacity) {
        newCapacity = (system->rootCapacity == 0)
            ? INIT_CHILDREN_CAPACITY
            : system->rootCapacity * 2;

        newRoots = (CommentNode**)realloc(
            system->rootComments,
            (size_t)newCapacity * sizeof(CommentNode*)
        );

        if (newRoots == NULL) {
            printf("内存扩展失败！\n");
            return 0;
        }

        system->rootComments = newRoots;
        system->rootCapacity = newCapacity;
    }

    comment->parent = NULL;
    comment->depth = 0;
    system->rootComments[system->rootCount] = comment;
    system->rootCount++;

    printf("主评论添加成功！评论 ID：%d\n", comment->id);
    return 1;
}

int addReply(CommentNode* parent, CommentNode* reply) {
    CommentNode** newChildren;
    int newCapacity;

    if (parent == NULL || reply == NULL) {
        return 0;
    }

    if (parent->depth >= MAX_DEPTH) {
        printf("超过最大嵌套深度（%d 层）！无法添加回复。\n", MAX_DEPTH);
        return 0;
    }

    if (parent->childCount >= parent->childCapacity) {
        newCapacity = (parent->childCapacity == 0)
            ? INIT_CHILDREN_CAPACITY
            : parent->childCapacity * 2;

        newChildren = (CommentNode**)realloc(
            parent->children,
            (size_t)newCapacity * sizeof(CommentNode*)
        );

        if (newChildren == NULL) {
            printf("内存扩展失败！\n");
            return 0;
        }

        parent->children = newChildren;
        parent->childCapacity = newCapacity;
    }

    parent->children[parent->childCount] = reply;
    reply->parent = parent;
    reply->depth = parent->depth + 1;
    parent->childCount++;

    printf("回复添加成功！评论 ID：%d\n", reply->id);
    return 1;
}

/* ---------- 树的遍历 ---------- */

void displayComment(CommentNode* node, int indent) {
    int i;

    if (node == NULL) {
        return;
    }

    for (i = 0; i < indent; i++) {
        printf("  ");
    }

    printf(
        "[%s] %s (点赞: %d, ID: %d)\n",
        node->author,
        node->content,
        node->likeCount,
        node->id
    );

    for (i = 0; i < node->childCount; i++) {
        displayComment(node->children[i], indent + 1);
    }
}

void postOrderTraverse(CommentNode* node, void (*visit)(CommentNode*)) {
    int i;

    if (node == NULL || visit == NULL) {
        return;
    }

    for (i = 0; i < node->childCount; i++) {
        postOrderTraverse(node->children[i], visit);
    }

    visit(node);
}

void displayAllComments(CommentSystem* system) {
    int i;

    if (system == NULL) {
        return;
    }

    if (system->rootCount == 0) {
        printf("暂无评论！\n");
        return;
    }

    printf("\n========== 评论列表 ==========\n");
    for (i = 0; i < system->rootCount; i++) {
        printf("\n--- 主评论 %d ---\n", i + 1);
        displayComment(system->rootComments[i], 0);
    }
    printf("\n==============================\n\n");
}

/* ---------- 查找操作 ---------- */

CommentNode* findCommentById(CommentNode* root, int id) {
    int i;
    CommentNode* found;

    if (root == NULL) {
        return NULL;
    }

    if (root->id == id) {
        return root;
    }

    for (i = 0; i < root->childCount; i++) {
        found = findCommentById(root->children[i], id);
        if (found != NULL) {
            return found;
        }
    }

    return NULL;
}

CommentNode* findCommentInSystem(CommentSystem* system, int id) {
    int i;
    CommentNode* found;

    if (system == NULL) {
        return NULL;
    }

    for (i = 0; i < system->rootCount; i++) {
        found = findCommentById(system->rootComments[i], id);
        if (found != NULL) {
            return found;
        }
    }

    return NULL;
}

void findCommentsByAuthor(
    CommentNode* root,
    const char* author,
    CommentNode** results,
    int* count,
    int maxResults
) {
    int i;

    if (
        root == NULL ||
        author == NULL ||
        results == NULL ||
        count == NULL ||
        *count >= maxResults
    ) {
        return;
    }

    if (strcmp(root->author, author) == 0) {
        results[*count] = root;
        (*count)++;
    }

    for (i = 0; i < root->childCount; i++) {
        findCommentsByAuthor(root->children[i], author, results, count, maxResults);
    }
}

/* ---------- 删除操作 ---------- */

void removeFromParent(CommentNode* parent, CommentNode* child) {
    int index = -1;
    int i;

    if (parent == NULL || child == NULL) {
        return;
    }

    for (i = 0; i < parent->childCount; i++) {
        if (parent->children[i] == child) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("未找到子节点！\n");
        return;
    }

    for (i = index; i < parent->childCount - 1; i++) {
        parent->children[i] = parent->children[i + 1];
    }

    parent->childCount--;
}

void deleteComment(CommentNode* node) {
    int i;

    if (node == NULL) {
        return;
    }

    for (i = node->childCount - 1; i >= 0; i--) {
        deleteComment(node->children[i]);
    }

    if (node->parent != NULL) {
        removeFromParent(node->parent, node);
    }

    free(node->children);
    free(node);
}

int deleteCommentFromSystem(CommentSystem* system, int id) {
    CommentNode* target;
    int i;
    int j;

    if (system == NULL) {
        return 0;
    }

    target = findCommentInSystem(system, id);
    if (target == NULL) {
        printf("未找到 ID 为 %d 的评论！\n", id);
        return 0;
    }

    if (target->parent == NULL) {
        for (i = 0; i < system->rootCount; i++) {
            if (system->rootComments[i] == target) {
                for (j = i; j < system->rootCount - 1; j++) {
                    system->rootComments[j] = system->rootComments[j + 1];
                }
                system->rootCount--;
                break;
            }
        }
    }

    deleteComment(target);
    printf("评论 %d 及其所有回复已删除！\n", id);
    return 1;
}

void clearCommentSystem(CommentSystem* system) {
    int i;

    if (system == NULL) {
        return;
    }

    for (i = 0; i < system->rootCount; i++) {
        deleteComment(system->rootComments[i]);
    }

    free(system->rootComments);
    system->rootComments = NULL;
    system->rootCount = 0;
    system->rootCapacity = 0;
}

/* ---------- 统计和辅助功能 ---------- */

int countAllComments(CommentNode* root) {
    int count;
    int i;

    if (root == NULL) {
        return 0;
    }

    count = 1;
    for (i = 0; i < root->childCount; i++) {
        count += countAllComments(root->children[i]);
    }

    return count;
}

int countTotalComments(CommentSystem* system) {
    int total = 0;
    int i;

    if (system == NULL) {
        return 0;
    }

    for (i = 0; i < system->rootCount; i++) {
        total += countAllComments(system->rootComments[i]);
    }

    return total;
}

int getTreeDepth(CommentNode* root) {
    int maxChildDepth = 0;
    int childDepth;
    int i;

    if (root == NULL) {
        return 0;
    }

    if (root->childCount == 0) {
        return 1;
    }

    for (i = 0; i < root->childCount; i++) {
        childDepth = getTreeDepth(root->children[i]);
        if (childDepth > maxChildDepth) {
            maxChildDepth = childDepth;
        }
    }

    return 1 + maxChildDepth;
}

static int getSystemDepth(CommentSystem* system) {
    int maxDepth = 0;
    int depth;
    int i;

    if (system == NULL) {
        return 0;
    }

    for (i = 0; i < system->rootCount; i++) {
        depth = getTreeDepth(system->rootComments[i]);
        if (depth > maxDepth) {
            maxDepth = depth;
        }
    }

    return maxDepth;
}

void likeComment(CommentNode* comment) {
    if (comment == NULL) {
        printf("评论不存在！\n");
        return;
    }

    comment->likeCount++;
    printf("评论 %d 点赞成功！当前点赞数：%d\n", comment->id, comment->likeCount);
}

void inputCommentInfo(char* content, char* author) {
    if (content == NULL || author == NULL) {
        return;
    }

    content[0] = '\0';
    author[0] = '\0';

    while (isBlank(content)) {
        if (!readLine("请输入评论内容：", content, MAX_CONTENT_LEN)) {
            return;
        }
        if (isBlank(content)) {
            puts("评论内容不能为空！");
        }
    }

    while (isBlank(author)) {
        if (!readLine("请输入作者名称：", author, MAX_AUTHOR_LEN)) {
            return;
        }
        if (isBlank(author)) {
            puts("作者名称不能为空！");
        }
    }
}

/* ---------- 菜单系统 ---------- */

void showMainMenu(void) {
    printf("\n========== 评论系统 ==========\n");
    printf("1. 添加主评论\n");
    printf("2. 添加回复\n");
    printf("3. 显示所有评论\n");
    printf("4. 查找评论\n");
    printf("5. 删除评论\n");
    printf("6. 点赞评论\n");
    printf("7. 统计信息\n");
    printf("0. 退出程序\n");
    printf("================================\n");
}

void showSearchMenu(void) {
    printf("\n========== 查找评论 ==========\n");
    printf("1. 根据 ID 查找\n");
    printf("2. 根据作者查找\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
}

static void addMainComment(CommentSystem* system) {
    char content[MAX_CONTENT_LEN];
    char author[MAX_AUTHOR_LEN];
    CommentNode* newComment;

    inputCommentInfo(content, author);
    if (isBlank(content) || isBlank(author)) {
        return;
    }

    newComment = createCommentNode(system->nextId, content, author);
    if (newComment != NULL && addRootComment(system, newComment)) {
        system->nextId++;
    } else {
        freeSingleNode(newComment);
    }
}

static void addCommentReply(CommentSystem* system) {
    int parentId;
    CommentNode* parent;
    CommentNode* newReply;
    char content[MAX_CONTENT_LEN];
    char author[MAX_AUTHOR_LEN];

    if (!readInt("请输入父评论 ID：", &parentId)) {
        return;
    }

    parent = findCommentInSystem(system, parentId);
    if (parent == NULL) {
        printf("未找到 ID 为 %d 的评论！\n", parentId);
        return;
    }

    if (parent->depth >= MAX_DEPTH) {
        printf("超过最大嵌套深度（%d 层）！无法添加回复。\n", MAX_DEPTH);
        return;
    }

    inputCommentInfo(content, author);
    if (isBlank(content) || isBlank(author)) {
        return;
    }

    newReply = createCommentNode(system->nextId, content, author);
    if (newReply != NULL && addReply(parent, newReply)) {
        system->nextId++;
    } else {
        freeSingleNode(newReply);
    }
}

static void searchComments(CommentSystem* system) {
    int choice;
    int commentId;
    int i;
    int j;
    int count;
    char author[MAX_AUTHOR_LEN];
    CommentNode* found;
    CommentNode* results[MAX_AUTHOR_RESULTS];

    while (1) {
        showSearchMenu();
        if (!readInt("请选择操作：", &choice)) {
            return;
        }

        switch (choice) {
        case 1:
            if (!readInt("请输入评论 ID：", &commentId)) {
                return;
            }
            found = findCommentInSystem(system, commentId);
            if (found != NULL) {
                printf("\n找到评论：\n");
                displayComment(found, 0);
            } else {
                printf("未找到 ID 为 %d 的评论！\n", commentId);
            }
            break;

        case 2:
            if (!readLine("请输入作者名称：", author, sizeof(author))) {
                return;
            }

            printf("\n%s 的所有评论：\n", author);
            found = NULL;
            for (i = 0; i < system->rootCount; i++) {
                count = 0;
                findCommentsByAuthor(
                    system->rootComments[i],
                    author,
                    results,
                    &count,
                    MAX_AUTHOR_RESULTS
                );

                for (j = 0; j < count; j++) {
                    found = results[j];
                    displayComment(found, 0);
                    printf("\n");
                }
            }

            if (found == NULL) {
                printf("未找到作者 %s 的评论！\n", author);
            }
            break;

        case 0:
            return;

        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

static void showStatistics(CommentSystem* system) {
    int total;
    float averageReplies;

    total = countTotalComments(system);
    printf("\n========== 统计信息 ==========\n");
    printf("主评论数量：%d\n", system->rootCount);
    printf("总评论数量：%d\n", total);

    if (system->rootCount > 0) {
        averageReplies = (float)(total - system->rootCount) / (float)system->rootCount;
        printf("平均每主评论回复数：%.2f\n", averageReplies);
    } else {
        printf("平均每主评论回复数：0.00\n");
    }

    printf("最大评论层数：%d\n", getSystemDepth(system));
    printf("==============================\n\n");
}

int main(void) {
    CommentSystem system;
    int choice;
    int commentId;
    CommentNode* target;

    initCommentSystem(&system);
    printf("欢迎使用评论系统！\n");

    while (1) {
        showMainMenu();
        if (!readInt("请选择操作：", &choice)) {
            break;
        }

        switch (choice) {
        case 1:
            addMainComment(&system);
            break;

        case 2:
            addCommentReply(&system);
            break;

        case 3:
            displayAllComments(&system);
            break;

        case 4:
            searchComments(&system);
            break;

        case 5:
            if (readInt("请输入要删除的评论 ID：", &commentId)) {
                deleteCommentFromSystem(&system, commentId);
            }
            break;

        case 6:
            if (readInt("请输入要点赞的评论 ID：", &commentId)) {
                target = findCommentInSystem(&system, commentId);
                if (target != NULL) {
                    likeComment(target);
                } else {
                    printf("未找到 ID 为 %d 的评论！\n", commentId);
                }
            }
            break;

        case 7:
            showStatistics(&system);
            break;

        case 0:
            printf("感谢使用，再见！\n");
            clearCommentSystem(&system);
            return 0;

        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }

    clearCommentSystem(&system);
    return 0;
}
