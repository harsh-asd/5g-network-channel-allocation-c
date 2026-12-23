#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CHANNELS 8
#define MAX_PRIORITY 3
#define MAX_TYPE_LEN 20
#define SIM_TICKS 12

typedef struct Request {
    int id;
    char type[MAX_TYPE_LEN];
    int priority;
    int arrival_time;
    int duration;
    int remaining_time;
    int assigned_channel;
    struct Request *next;
} Request;

typedef struct {
    int id;
    int busy;
    int request_id;
    char type[MAX_TYPE_LEN];
    int priority;
    int remaining_time;
} Channel;

typedef struct {
    Request *front;
    Request *rear;
    int size;
} Queue;

void initQueue(Queue *q) {
    q->front = q->rear = NULL;
    q->size = 0;
}

int isEmpty(Queue *q) {
    return q->front == NULL;
}

Request* createRequest(int id, const char *type, int priority, int arrival_time, int duration) {
    Request *r = (Request*)malloc(sizeof(Request));
    r->id = id;
    strcpy(r->type, type);
    r->priority = priority;
    r->arrival_time = arrival_time;
    r->duration = duration;
    r->remaining_time = duration;
    r->assigned_channel = -1;
    r->next = NULL;
    return r;
}

void enqueue(Queue *q, Request *r) {
    r->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = r;
    } else {
        q->rear->next = r;
        q->rear = r;
    }
    q->size++;
}

Request* dequeue(Queue *q) {
    if (isEmpty(q)) return NULL;
    Request *temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    temp->next = NULL;
    q->size--;
    return temp;
}

void initChannels(Channel channels[], int n) {
    for (int i = 0; i < n; i++) {
        channels[i].id = i + 1;
        channels[i].busy = 0;
        channels[i].request_id = -1;
        strcpy(channels[i].type, "-");
        channels[i].priority = 0;
        channels[i].remaining_time = 0;
    }
}

void printQueues(Queue high, Queue medium, Queue low) {
    printf("\nQueue Status:\n");
    printf("High Priority   : %d request(s)\n", high.size);
    printf("Medium Priority : %d request(s)\n", medium.size);
    printf("Low Priority    : %d request(s)\n", low.size);
}

void printChannels(Channel channels[], int n) {
    printf("\nChannel Status:\n");
    printf("---------------------------------------------------------------\n");
    printf("| Channel | State | Request ID | Type       | Priority | Time |\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("|   %2d    | %-5s |    %-6d | %-10s |    %-5d |  %-3d |\n",
               channels[i].id,
               channels[i].busy ? "Busy" : "Free",
               channels[i].request_id,
               channels[i].type,
               channels[i].priority,
               channels[i].remaining_time);
    }
    printf("---------------------------------------------------------------\n");
}

int findFreeChannel(Channel channels[], int n) {
    for (int i = 0; i < n; i++) {
        if (!channels[i].busy) return i;
    }
    return -1;
}

void allocateRequests(Queue *high, Queue *medium, Queue *low, Channel channels[], int n) {
    Queue *levels[3] = {high, medium, low};
    for (int p = 0; p < 3; p++) {
        while (!isEmpty(levels[p])) {
            int ch = findFreeChannel(channels, n);
            if (ch == -1) return;
            Request *r = dequeue(levels[p]);
            channels[ch].busy = 1;
            channels[ch].request_id = r->id;
            strcpy(channels[ch].type, r->type);
            channels[ch].priority = r->priority;
            channels[ch].remaining_time = r->remaining_time;
            r->assigned_channel = channels[ch].id;
            printf("Allocated Request %d (%s, P%d) to Channel %d for %d tick(s).\n",
                   r->id, r->type, r->priority, channels[ch].id, r->duration);
            free(r);
        }
    }
}

void processChannels(Channel channels[], int n) {
    for (int i = 0; i < n; i++) {
        if (channels[i].busy) {
            channels[i].remaining_time--;
            if (channels[i].remaining_time <= 0) {
                printf("Channel %d released Request %d (%s).\n",
                       channels[i].id, channels[i].request_id, channels[i].type);
                channels[i].busy = 0;
                channels[i].request_id = -1;
                strcpy(channels[i].type, "-");
                channels[i].priority = 0;
                channels[i].remaining_time = 0;
            }
        }
    }
}

void addSampleRequests(Queue *high, Queue *medium, Queue *low, int tick, int *id_counter) {
    if (tick == 0) {
        enqueue(high, createRequest((*id_counter)++, "Emergency", 1, tick, 3));
        enqueue(medium, createRequest((*id_counter)++, "Voice", 2, tick, 4));
        enqueue(low, createRequest((*id_counter)++, "Data", 3, tick, 5));
    }
    if (tick == 2) {
        enqueue(high, createRequest((*id_counter)++, "Emergency", 1, tick, 2));
        enqueue(medium, createRequest((*id_counter)++, "Video", 2, tick, 3));
    }
    if (tick == 4) {
        enqueue(low, createRequest((*id_counter)++, "Data", 3, tick, 4));
        enqueue(medium, createRequest((*id_counter)++, "Voice", 2, tick, 2));
    }
    if (tick == 6) {
        enqueue(high, createRequest((*id_counter)++, "Emergency", 1, tick, 3));
        enqueue(low, createRequest((*id_counter)++, "IoT", 3, tick, 2));
    }
    if (tick == 8) {
        enqueue(medium, createRequest((*id_counter)++, "Video", 2, tick, 4));
        enqueue(low, createRequest((*id_counter)++, "Data", 3, tick, 3));
    }
}

int main() {
    Channel channels[MAX_CHANNELS];
    Queue high, medium, low;
    int request_id = 1;

    initChannels(channels, MAX_CHANNELS);
    initQueue(&high);
    initQueue(&medium);
    initQueue(&low);

    printf("=== 5G Network Channel Allocation Simulation ===\n");
    printf("Channels: %d | Priority Levels: High, Medium, Low\n", MAX_CHANNELS);

    for (int tick = 0; tick < SIM_TICKS; tick++) {
        printf("\n\n===== TIME TICK %d =====\n", tick);
        addSampleRequests(&high, &medium, &low, tick, &request_id);
        processChannels(channels, MAX_CHANNELS);
        allocateRequests(&high, &medium, &low, channels, MAX_CHANNELS);
        printQueues(high, medium, low);
        printChannels(channels, MAX_CHANNELS);
    }

    while (!isEmpty(&high)) free(dequeue(&high));
    while (!isEmpty(&medium)) free(dequeue(&medium));
    while (!isEmpty(&low)) free(dequeue(&low));

    printf("\nSimulation completed successfully.\n");
    return 0;
}
