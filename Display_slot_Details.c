#include "main.h"

void DisplayStatus(ParkingSlot slots[],Queue *q){
    printf("------Slot occupancy table------");
    printf("\nSlot | Category | Status | Ticket ID | Plate\n");
    for(int i=0;i<MAX_SLOTS;i++){
        if(slots[i].is_occupied==1){
            printf("%-4d %-8s OCCUPIED       %-4d       %-8s\n",slots[i].slot_id,
            getCategoryName(slots[i].category),slots[i].parked_vehicle->ticket_id,slots[i].parked_vehicle->plate_number);
        }else{
            printf("%-4d %-8s VACANT         -           -\n",slots[i].slot_id,getCategoryName(slots[i].category));
        }
        
    }
    printf("\n");
    printf("\n--- Waiting Queue(%d waiting) ---\n",q->count);
    if(q->front==NULL)
        printf("Waiting queue is empty\n");
    else{
        Vehicle *cur=q->front;
        int pos=1;
        while(cur!=NULL){
            printf("position:%d plate_number:%s Category:%s\n",pos,cur->plate_number,getCategoryName(cur->type));
            cur=cur->next;
            pos++;
        }
    }
}



