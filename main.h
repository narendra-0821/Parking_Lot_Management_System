#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SLOTS 10
typedef enum {
	BIKE=1,CAR=2,TRUCK=3
}VehicleType;
typedef struct Vehicle{
	char plate_number[20];
	VehicleType type;
	time_t entry_time;
	int ticket_id ;
	struct Vehicle *next;
}Vehicle;
typedef struct{
	int slot_id;
	VehicleType category;
	int is_occupied;
	Vehicle *parked_vehicle;
}ParkingSlot;

typedef struct{
	Vehicle *front;
	Vehicle *rear;
	int count;
}Queue;

void InitQueue(Queue *q);
void InitLot(ParkingSlot slot[]);
const char* getCategoryName(VehicleType type);

int getPriceOfVehicle(int type);

int enqueue(Queue *q,Vehicle *v);
Vehicle* dequeueByCategory(Queue *q,VehicleType category);

void parkVehicle(ParkingSlot slots[],Queue *q,int *next_ticket_id);
void exitVehicle(ParkingSlot slots[],Queue *q,int *next_ticket_id);

void DisplayStatus(ParkingSlot slots[],Queue *q);
void printMenu();

void load_Data(ParkingSlot slots[],Queue *q,int *next_ticket_id);
void saveData(ParkingSlot slots[],Queue *q,int next_ticket_id);
