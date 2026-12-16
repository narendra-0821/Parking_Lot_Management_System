#include "main.h"

void parkVehicle(ParkingSlot slots[],Queue *q,int *next_ticket_id){
	char plate_num[20];
	int category;
	printf("enter plate number of vehicle\n");
	scanf("%19s",plate_num);
	printf("enter category(1,2,3) 1.BIKE, 2.CAR, 3.TRUCK: \n");
	scanf("%d",&category);
	if(category<1 || category>3){
		printf("No selected category available\n");
		return;
	}
	Vehicle *v=malloc(sizeof(Vehicle));
	if(v==NULL){
		perror("memory eeror:");
		return;
	}
	strcpy(v->plate_number,plate_num);
	v->type=category;
	v->next=NULL;
	int found=-1;
	for(int i=0;i<MAX_SLOTS;i++){
		if(slots[i].category==v->type && slots[i].is_occupied==0){
			found=i;
			break;
		}
	}
	if(found!=-1){
		slots[found].is_occupied=1;
		slots[found].parked_vehicle=v;
		v->entry_time=time(NULL);
		v->ticket_id=(*next_ticket_id)++;
		printf("ticked ID:%d\n",v->ticket_id); 
		printf("slot ID:%d\n", slots[found].slot_id);
		printf("Plate Number:%s\n",v->plate_number);
		printf("Vehicle Type:%s\n",getCategoryName(v->type));
		printf("entry Time: %s\n",ctime(&v->entry_time));
		saveData(slots,q, *next_ticket_id);
	}else{
		v->ticket_id=0;
		v->entry_time=0;
		int position=enqueue(q,v);
		saveData(slots,q, *next_ticket_id);
		printf("your queue position is %d, Please wait\n",position);
	}

}
