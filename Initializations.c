#include "main.h"
void InitLot(ParkingSlot slot[]){
	for(int i=0;i<MAX_SLOTS;i++){
		slot[i].slot_id=1+i;
		slot[i].is_occupied=0;
		slot[i].parked_vehicle=NULL;
		if(i<4)
			slot[i].category=BIKE;
		else if(i<8)
			slot[i].category=CAR;
		else
			slot[i].category=TRUCK;
	}
}
void InitQueue(Queue *q){
	q->front=NULL;
	q->rear=NULL;
	q->count =0;
}
void printMenu(){
    printf("1.Park Vehicle, 2.Exit Vehicle, 3.View Live Status, 4.Exit Program\n");
    printf("Enter you choice: ");
}
int enqueue(Queue *q,Vehicle *v){
	v->next=NULL;
	if(q->front==NULL){
		q->front=v;
		q->rear=v;
	}else{
		q->rear->next=v;
		q->rear=v;
	}
	q->count++;
	return q->count;
}
Vehicle* dequeueByCategory(Queue *q,VehicleType category){
	Vehicle *cur=q->front;
	Vehicle *prev=NULL;
	while(cur!=NULL && cur->type!=category){
		prev=cur;
		cur=cur->next;
	}
	if(cur==NULL)   //no waiting vehicle matched
		return NULL;
	if(prev==NULL)
		q->front=cur->next;
	else if(prev!=NULL)
		prev->next=cur->next;
	if(cur==q->rear)
		q->rear=prev;

	cur->next=NULL;
	 q->count--;
	 return cur;
}

const char* getCategoryName(VehicleType type){
	switch(type){
		case BIKE: return "BIKE";
		case CAR:   return "CAR";
        case TRUCK: return "TRUCK";
        default:    return "UNKNOWN";
	}
}
