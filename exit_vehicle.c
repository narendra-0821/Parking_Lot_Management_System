#include "main.h"

int getPriceOfVehicle(int type){
	switch(type){
		case 1:return 2;
		case 2:return 5;
		case 3:return 10;
		default:return 0;
	}
}
void exitVehicle(ParkingSlot slots[],Queue *q,int *next_ticket_id){
	int ticket;
	printf("enter ticket id to exit:\n");
	scanf("%d",&ticket);
	int found=-1;
	for(int i=0;i<MAX_SLOTS;i++){
		if(slots[i].is_occupied==1 && slots[i].parked_vehicle->ticket_id==ticket){
		    found=i;
		    break;
		}
	}
	
	if(found==-1){
	   	printf("Inactive Ticket ID\n");
		return; 
	}
    Vehicle *v=slots[found].parked_vehicle;
	time_t exit_time=time(NULL);
	double sec=difftime(exit_time,v->entry_time);
	long seconds=(long)sec;
	long hours=(seconds<=0)?1:(seconds+3599)/3600;  //3599 rounds any partial hour up
	long bill=getPriceOfVehicle(slots[found].category)*hours;
	printf("\n----------exit receipt----------\n");
	printf("Ticket ID:%d   Slot ID:%d\n",v->ticket_id,slots[found].slot_id);
	printf("Plate Number:%s\n",v->plate_number);
	printf("Category:%s\n",getCategoryName(slots[found].category));
	printf("Entry Time: %s\n",ctime(&v->entry_time));
	printf("Exit Time: %s\n",ctime(&exit_time));
	printf("Parking Duration(hour's):%ld     ::     Total Bill=$%ld.00\n",hours,bill);

	free(v);
	slots[found].parked_vehicle=NULL;
	slots[found].is_occupied=0;
	
	//for auto assigning
	Vehicle *waiting=dequeueByCategory(q,slots[found].category);
	if(waiting!=NULL){
	    slots[found].is_occupied=1;
	    slots[found].parked_vehicle=waiting;
	    waiting->entry_time=time(NULL);
	    waiting->ticket_id=(*next_ticket_id)++;
	    printf("\n--Auto assigned from waiting queue--\n");
	    printf("Ticket ID: %d | Slot ID: %d\n", waiting->ticket_id, slots[found].slot_id);
        printf("Plate Number: %s | Category: %s\n",waiting->plate_number, getCategoryName(waiting->type));
        printf("Entry Time: %s", ctime(&waiting->entry_time));
	}
	saveData(slots,q,*next_ticket_id);

}

