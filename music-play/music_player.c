#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

typedef struct ListNode {
    Song song;
    struct ListNode* next;
} ListNode;

typedef struct QueueNode {
    Song song;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

typedef struct StackNode {
    Song song;
    struct StackNode* next;
} StackNode;

typedef struct Stack {
    StackNode* top;
    int size;
} Stack;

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

static void printSongDetails(const Song* song) {
    if (song == NULL) {
        return;
    }

    printf("  名称：%s\n", song->name);
    printf("  歌手：%s\n", song->artist);
    printf("  专辑：%s\n", song->album);
}

/* ---------- 链表操作：歌曲列表 ---------- */

ListNode* createListNode(Song song) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));

    if (node == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }

    node->song = song;
    node->next = NULL;
    return node;
}

void addSongToList(ListNode** head, Song song) {
    ListNode* newNode;
    ListNode* current;

    if (head == NULL) {
        return;
    }

    newNode = createListNode(song);
    if (newNode == NULL) {
        return;
    }

    if (*head == NULL) {
        *head = newNode;
    } else {
        current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }

    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

ListNode* findSongInList(ListNode* head, const char* name) {
    ListNode* current = head;

    if (name == NULL) {
        return NULL;
    }

    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

int deleteSongFromList(ListNode** head, const char* name) {
    ListNode* current;
    ListNode* prev = NULL;

    if (head == NULL || name == NULL) {
        return 0;
    }

    if (*head == NULL) {
        printf("歌曲列表为空！\n");
        return 0;
    }

    current = *head;
    if (strcmp(current->song.name, name) == 0) {
        *head = current->next;
        free(current);
        printf("歌曲 \"%s\" 删除成功！\n", name);
        return 1;
    }

    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    prev->next = current->next;
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

void displayAllSongs(ListNode* head) {
    int index = 1;
    ListNode* current = head;

    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("----------------------------------------------------------------------------\n");

    while (current != NULL) {
        printf(
            "%-4d %-30s %-20s %-30s\n",
            index++,
            current->song.name,
            current->song.artist,
            current->song.album
        );
        current = current->next;
    }

    printf("================================\n\n");
}

int modifySongInList(ListNode* head, const char* name) {
    ListNode* node;
    char newValue[MAX_NAME_LEN];

    node = findSongInList(head, name);
    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printSongDetails(&node->song);
    printf("\n请输入新的信息，直接回车可保持原值：\n");

    if (!readLine("新名称：", newValue, sizeof(newValue))) {
        return 0;
    }
    if (newValue[0] != '\0') {
        strcpy(node->song.name, newValue);
    }

    if (!readLine("新歌手：", newValue, sizeof(newValue))) {
        return 0;
    }
    if (newValue[0] != '\0') {
        strcpy(node->song.artist, newValue);
    }

    if (!readLine("新专辑：", newValue, sizeof(newValue))) {
        return 0;
    }
    if (newValue[0] != '\0') {
        strcpy(node->song.album, newValue);
    }

    printf("修改成功！\n");
    return 1;
}

void sortSongsByName(ListNode** head) {
    int swapped;
    ListNode* ptr1;
    ListNode* lptr = NULL;

    if (head == NULL || *head == NULL || (*head)->next == NULL) {
        printf("歌曲列表无需排序！\n");
        return;
    }

    do {
        swapped = 0;
        ptr1 = *head;

        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                Song temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

int getListLength(ListNode* head) {
    int count = 0;
    ListNode* current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}

int getRandomSong(ListNode* head, Song* song) {
    int length = getListLength(head);
    int target;
    int index = 0;
    ListNode* current = head;

    if (length == 0 || song == NULL) {
        return 0;
    }

    target = rand() % length;
    while (current != NULL) {
        if (index == target) {
            *song = current->song;
            return 1;
        }
        index++;
        current = current->next;
    }

    return 0;
}

/* ---------- 队列操作：播放列表 ---------- */

void initQueue(Queue* queue) {
    if (queue == NULL) {
        return;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

static int appendToQueue(Queue* queue, const Song* song) {
    QueueNode* newNode;

    if (queue == NULL || song == NULL) {
        return 0;
    }

    newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return 0;
    }

    newNode->song = *song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }

    queue->size++;
    return 1;
}

void enqueue(Queue* queue, Song song) {
    if (appendToQueue(queue, &song)) {
        printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
    }
}

int dequeue(Queue* queue, Song* song) {
    QueueNode* temp;

    if (queue == NULL || song == NULL) {
        return 0;
    }

    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    temp = queue->front;
    *song = temp->song;
    queue->front = queue->front->next;

    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;
    return 1;
}

void displayQueue(Queue* queue) {
    int index = 1;
    QueueNode* current;

    if (queue == NULL) {
        return;
    }

    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("----------------------------------------------------------------------------\n");

    current = queue->front;
    while (current != NULL) {
        printf(
            "%-4d %-30s %-20s %-30s\n",
            index++,
            current->song.name,
            current->song.artist,
            current->song.album
        );
        current = current->next;
    }

    printf("================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

void clearQueue(Queue* queue) {
    QueueNode* temp;

    if (queue == NULL) {
        return;
    }

    while (queue->front != NULL) {
        temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }

    queue->rear = NULL;
    queue->size = 0;
}

void shuffleQueue(Queue* queue) {
    int size;
    int i;
    Song* songs;
    QueueNode* current;
    Queue shuffledQueue;

    if (queue == NULL || queue->front == NULL || queue->size <= 1) {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    size = queue->size;
    songs = (Song*)malloc((size_t)size * sizeof(Song));
    if (songs == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    current = queue->front;
    for (i = 0; i < size; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    for (i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Song temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    initQueue(&shuffledQueue);
    for (i = 0; i < size; i++) {
        if (!appendToQueue(&shuffledQueue, &songs[i])) {
            clearQueue(&shuffledQueue);
            free(songs);
            return;
        }
    }

    clearQueue(queue);
    *queue = shuffledQueue;
    free(songs);
    printf("播放队列已随机打乱！\n");
}

/* ---------- 栈操作：播放历史 ---------- */

void initStack(Stack* stack) {
    if (stack == NULL) {
        return;
    }

    stack->top = NULL;
    stack->size = 0;
}

void push(Stack* stack, Song song) {
    StackNode* newNode;

    if (stack == NULL) {
        return;
    }

    newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

int pop(Stack* stack, Song* song) {
    StackNode* temp;

    if (stack == NULL || song == NULL) {
        return 0;
    }

    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }

    temp = stack->top;
    *song = temp->song;
    stack->top = stack->top->next;
    free(temp);
    stack->size--;
    return 1;
}

void displayStack(Stack* stack) {
    int index = 1;
    StackNode* current;

    if (stack == NULL) {
        return;
    }

    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("----------------------------------------------------------------------------\n");

    current = stack->top;
    while (current != NULL) {
        printf(
            "%-4d %-30s %-20s %-30s\n",
            index++,
            current->song.name,
            current->song.artist,
            current->song.album
        );
        current = current->next;
    }

    printf("================================\n");
    printf("历史记录中共有 %d 首歌曲\n\n", stack->size);
}

void clearStack(Stack* stack) {
    StackNode* temp;

    if (stack == NULL) {
        return;
    }

    while (stack->top != NULL) {
        temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }

    stack->size = 0;
}

/* ---------- 菜单与交互 ---------- */

Song inputSong(void) {
    Song song;
    song.name[0] = '\0';
    song.artist[0] = '\0';
    song.album[0] = '\0';

    while (song.name[0] == '\0') {
        if (!readLine("请输入歌曲名称：", song.name, sizeof(song.name))) {
            return song;
        }
        if (song.name[0] == '\0') {
            puts("歌曲名称不能为空！");
        }
    }

    readLine("请输入歌手：", song.artist, sizeof(song.artist));
    readLine("请输入专辑：", song.album, sizeof(song.album));
    return song;
}

void showMainMenu(void) {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机播放（从歌曲列表中随机选择）\n");
    printf("0. 退出程序\n");
    printf("================================\n");
}

void showSongMenu(void) {
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
}

void showQueueMenu(void) {
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
}

static void handleSongMenu(ListNode** songList) {
    int choice;
    char name[MAX_NAME_LEN];
    ListNode* found;
    Song song;

    while (1) {
        showSongMenu();
        if (!readInt("请选择操作：", &choice)) {
            return;
        }

        switch (choice) {
        case 1:
            song = inputSong();
            if (song.name[0] != '\0') {
                addSongToList(songList, song);
            }
            break;
        case 2:
            readLine("请输入要删除的歌曲名称：", name, sizeof(name));
            deleteSongFromList(songList, name);
            break;
        case 3:
            readLine("请输入要修改的歌曲名称：", name, sizeof(name));
            modifySongInList(*songList, name);
            break;
        case 4:
            readLine("请输入要查询的歌曲名称：", name, sizeof(name));
            found = findSongInList(*songList, name);
            if (found != NULL) {
                printf("\n找到歌曲：\n");
                printSongDetails(&found->song);
            } else {
                printf("未找到歌曲 \"%s\"！\n", name);
            }
            break;
        case 5:
            displayAllSongs(*songList);
            break;
        case 6:
            sortSongsByName(songList);
            break;
        case 0:
            return;
        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

static void handleQueueMenu(ListNode* songList, Queue* playQueue) {
    int choice;
    char name[MAX_NAME_LEN];
    ListNode* found;

    while (1) {
        showQueueMenu();
        if (!readInt("请选择操作：", &choice)) {
            return;
        }

        switch (choice) {
        case 1:
            readLine("请输入要添加到播放队列的歌曲名称：", name, sizeof(name));
            found = findSongInList(songList, name);
            if (found != NULL) {
                enqueue(playQueue, found->song);
            } else {
                printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
            }
            break;
        case 2:
            displayQueue(playQueue);
            break;
        case 3:
            clearQueue(playQueue);
            printf("播放队列已清空！\n");
            break;
        case 4:
            shuffleQueue(playQueue);
            break;
        case 0:
            return;
        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

static void playSong(const Song* song, Stack* playHistory) {
    if (song == NULL || playHistory == NULL) {
        return;
    }

    printf("\n正在播放：\n");
    printSongDetails(song);
    printf("播放完成！\n");
    push(playHistory, *song);
}

int main(void) {
    ListNode* songList = NULL;
    Queue playQueue;
    Stack playHistory;
    Song song;
    int choice;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));

    printf("欢迎使用音乐播放器！\n");

    while (1) {
        showMainMenu();
        if (!readInt("请选择操作：", &choice)) {
            break;
        }

        switch (choice) {
        case 1:
            handleSongMenu(&songList);
            break;
        case 2:
            handleQueueMenu(songList, &playQueue);
            break;
        case 3:
            displayStack(&playHistory);
            break;
        case 4:
            if (dequeue(&playQueue, &song)) {
                playSong(&song, &playHistory);
            }
            break;
        case 5:
            if (getRandomSong(songList, &song)) {
                playSong(&song, &playHistory);
            } else {
                printf("歌曲列表为空，无法随机播放！\n");
            }
            break;
        case 0:
            printf("感谢使用，再见！\n");
            clearStack(&playHistory);
            clearQueue(&playQueue);
            while (songList != NULL) {
                ListNode* temp = songList;
                songList = songList->next;
                free(temp);
            }
            return 0;
        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }

    clearStack(&playHistory);
    clearQueue(&playQueue);
    while (songList != NULL) {
        ListNode* temp = songList;
        songList = songList->next;
        free(temp);
    }

    return 0;
}
