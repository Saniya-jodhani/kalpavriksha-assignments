#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 1009
#define MAX_PROCESSES 1000
#define MAX_KILLS 1000

typedef enum {
    READY,
    WAITING,
    RUNNING,
    TERMINATED,
    KILLED
} State;

typedef struct Process{
    char name[101];
    int pid;
    int cpu_burst;
    int io_start;
    int io_duration;
    int cpu_done;
    int io_remaining;
    int io_requested;
    int completion_time;
    State state;
} Process;

typedef struct QueueNode{
    Process* process;
    struct QueueNode* next;

} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
    
}Queue;

typedef struct HashNode {
    int pid;
    Process* process;
    struct HashNode* next;
} HashNode;

HashNode* hashTable[HASH_SIZE] = {NULL};

typedef struct {
    int pid;
    int time;
    int processed;
}KillEvent;

int hashFunction(int pid){
    return pid % HASH_SIZE;
}

void hashInsert(Process* p){
    int index = hashFunction(p->pid);
    HashNode* newNode = malloc(sizeof(HashNode));
    newNode->pid = p->pid;
    newNode->process = p;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

Process *hashSearch(int pid){
    int index = hashFunction(pid);
    HashNode* temp = hashTable[index];
    while(temp!=NULL){
        if(temp->pid == pid){
            return temp->process;

        } 
        temp = temp->next;
    }
    return NULL;
}

void initQueue(Queue* q){
    q->front = NULL;
    q->rear = NULL;
}

int isEmpty(Queue* q){
    return q->front == NULL;
}

void enqueue(Queue* q, Process* p){
    QueueNode* newNode = malloc(sizeof(QueueNode));
    newNode->process = p;
    newNode->next = NULL;

    if(isEmpty(q)){
        q->front = newNode;
        q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

Process *dequeue(Queue *q){
    if(isEmpty(q)){
        return NULL;
    }
    QueueNode *temp = q->front;
    Process *p = temp->process;
    q->front = q->front->next;

    if(q-> front == NULL){
        q->rear = NULL;
    }
    free(temp);

    return p;
}

void removeFronQueue(Queue *q, int pid){
    QueueNode *temp = q->front;
    QueueNode *prev = NULL;

    while(temp!=NULL){
        if(temp->process->pid == pid){
            if(prev == NULL){
                q->front = temp->next;
            } else{
                prev->next  = temp->next;
            }
            if(q->rear == temp){
                q->rear = prev;
            }
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

void updateIO(Queue *waiting, Queue *ready){
    QueueNode *temp = waiting->front;
    QueueNode *prev = NULL;

    while(temp != NULL){
        Process *p = temp->process;
        p->io_remaining--;

        if(p->io_remaining==0){
            QueueNode *completed = temp;

            if(prev == NULL){
                waiting->front = temp->next;
            } else{
                prev->next = temp->next;
            }

            if(waiting->rear == temp){
                waiting->rear = prev;
            }
            temp = temp->next;

            p->state = READY;
            enqueue(ready, p);

            free(completed);
        } else{
            prev = temp;
            temp = temp->next;
        }
    }
}

void terminateProcess( Process *p, Queue *terminated, int currentTime){
    p->state = TERMINATED;
    p->completion_time = currentTime;
    enqueue(terminated,p);
}

void handleKillEvents(KillEvent kills[], int killCount, int currentTime , Process **running, Queue *ready, Queue *waiting , Queue *terminated , int *finishedCount){
    for(int i=0; i < killCount; i++){
        if(kills[i].time == currentTime && !kills[i].processed){
            kills[i].processed =1 ;
            Process *p = hashSearch(kills[i].pid);

            if(p==NULL){
                continue;
            }
            if (p->state == TERMINATED ||
                p->state == KILLED) {
                continue;
            }
            if(*running == p){
                *running = NULL;
            }
            removeFronQueue(ready,p->pid);
            removeFronQueue(waiting, p->pid);

            p->state = KILLED;
            p->completion_time = currentTime;

            (*finishedCount)++;
        }
    }
}

void scheduler(Process Processes[], int processCount, KillEvent kills[], int killCount){
    Queue ready, waiting, terminated;
    initQueue(&ready);
    initQueue(&waiting);
    initQueue(&terminated);

    for(int i=0; i < processCount; i++){
        Processes[i].state = READY;
        enqueue(&ready, &Processes[i]);
    }
    int currentTime =0;
    int finishedCount =0;

    Process *running = NULL;
    while(finishedCount < processCount){
        handleKillEvents(kills, killCount, currentTime, &running, &ready , &waiting , &terminated , &finishedCount);

        if(running==NULL){
            running = dequeue(&ready);
            if(running !=NULL){
                running->state = RUNNING;
            }
        }
        if(running == NULL){
            if(!isEmpty(&waiting)){
                updateIO(&waiting, &ready);
                currentTime++;
                continue;
            }
            break;
        }
        running-> cpu_done++;
        currentTime++;
        updateIO(&waiting , &ready);

        if(running->cpu_done >= running-> cpu_burst){
            terminateProcess(running , &terminated, currentTime);
            running = NULL;
        }

        else if(!running->io_requested && running->io_duration>0 && running->io_start>=0 && running->cpu_done>= running->io_start){
            running->io_requested=1;
            running->io_remaining = running->io_duration;
            running->state = WAITING;
            enqueue(&waiting , running);
            running = NULL;
        }
    }
}

void displayResult(Process Processes[], int count){
    printf("\n");
    printf("%-8s %-12s %-7s %-7s %-12s %-12s\n", "PID", "Name", "CPU", "IO",
           "Turnaround", "Waiting");
    
    for(int i=0; i < count ; i++){
        Process *p = &Processes[i];
        if(p->state == KILLED){
            printf("%-8d %-12s %-7d %-7d %-12s KILLED at %d\n",
                   p->pid,
                   p->name,
                   p->cpu_burst,
                   p->io_duration,
                   "-",
                   p->completion_time);
        }
        else {
            int turnaround = p->completion_time;

            int waiting = turnaround - p->cpu_burst;
             printf("%-8d %-12s %-7d %-7d %-12d %-12d\n",
                   p->pid,
                   p->name,
                   p->cpu_burst,
                   p->io_duration,
                   turnaround,
                   waiting);
        }
    }
}

int main(){
    Process processes[MAX_PROCESSES];
    KillEvent kills[MAX_KILLS];

    int processCount =0;
    int killCount =0;

    char token[101];

    while(scanf("%100s",token)==1){
        if(strcmp(token,"KILL")==0|| strcmp(token,"kill")==0){
            if(killCount >= MAX_KILLS){
                printf("Too many kill event.\n");
                return 1;
            }
            scanf("%d %d", &kills[killCount].pid,&kills[killCount].time);

            kills[killCount].processed =0;
            killCount++;
        }
        else{
            if(processCount >= MAX_PROCESSES){
                printf("Too many processes\n");
                return 1;
            }
            Process *p = &processes[processCount];
            strcpy(p->name , token);

            char ioStart[32];
            char ioDuration[32];

            scanf("%d %d %31s %31s",&p->pid,&p->cpu_burst,ioStart,ioDuration);

            if(strcmp(ioStart,"-")==0){
                p->io_start =-1;
                p->io_duration =0;
            } else{
                p->io_start = atoi(ioStart);
                p->io_duration = atoi(ioDuration);
            }
            p->cpu_done = 0;
             p->io_remaining = 0;
            p->io_requested = 0;
            p->completion_time = 0;
            hashInsert(p);

            processCount++;
        }
    }
    if (processCount == 0) {
        printf("No processes entered.\n");
        return 0;
    }
    scheduler(processes, processCount, kills, killCount);
    displayResult(processes, processCount);

    return 0;
}