#include "main.h"
void saveData(ParkingSlot slots[],Queue *q,int next_ticket_id){
	FILE *fp=fopen("parking_data.txt","w");
	if(fp==NULL){
		perror("File open err:");
		return;
	}
	int parked_count=0;
	for(int i=0;i<MAX_SLOTS;i++){
		if(slots[i].is_occupied==1 && slots[i].parked_vehicle!=NULL)
			parked_count++;
	}
	fprintf(fp,"%d %d\n",next_ticket_id,parked_count);
	for(int i=0;i<MAX_SLOTS;i++){
		if(slots[i].is_occupied==1 && slots[i].parked_vehicle!=NULL){
			Vehicle *v=slots[i].parked_vehicle;
			fprintf(fp,"%d %s %d %ld %d\n",slots[i].slot_id,v->plate_number,(int)v->type,(long)v->entry_time,v->ticket_id);
		}
	}
	fprintf(fp,"%d\n",q->count);
	Vehicle *current=q->front;
	while(current!=NULL){
		fprintf(fp,"%s %d\n", current->plate_number, (int)current->type);
	       	 current=current->next;
	}
	fclose(fp);
}

void load_Data(ParkingSlot slots[],Queue *q,int *next_ticket_id){
	FILE *fp=fopen("parking_data.txt","r");
	if(fp==NULL){
		perror("file open err:");
		return;
	}
	int parked_count=0;
	if (fscanf(fp,"%d %d",next_ticket_id,&parked_count) !=2) {
        	fclose(fp);
        	return;
   	 }
	 for(int i=0;i<parked_count;i++){
		int slot_id,type,ticket_id;
		char plate[20];
		long entry_time;
		if (fscanf(fp, "%d %19s %d %ld %d",&slot_id, plate, &type, &entry_time, &ticket_id) != 5) {
   			 break;
		}
		int index=slot_id-1; 
		if(index<0 || index>=MAX_SLOTS)
			continue;
		Vehicle *v=malloc(sizeof(Vehicle));
		if(v==NULL){
			perror("memory err:");
			break;
		}
		strcpy(v->plate_number,plate);
		v->type=(VehicleType)type;
		v->entry_time=(time_t)entry_time;
		v->ticket_id=ticket_id;
		v->next=NULL;
		slots[index].is_occupied=1;
		slots[index].parked_vehicle=v;
	}
	int queue_count = 0;
   	 if (fscanf(fp,"%d",&queue_count) ==1) {
        	for (int i=0;i<queue_count;i++) {
        	    char plate[20];
        	    int type;
        	    if (fscanf(fp,"%19s %d", plate,&type)!=2) break;
	            Vehicle *v = malloc(sizeof(Vehicle));
	            if (v==NULL) break;
		    strcpy(v->plate_number, plate);
        	    v->type=(VehicleType)type;
	            v->ticket_id=0;
	            v->entry_time=0;
	            v->next=NULL;
	            enqueue(q,v);
        	}
   	 }
	fclose(fp);
}
