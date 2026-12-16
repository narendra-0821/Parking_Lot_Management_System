#include "main.h"

int main(){
    int choice;
    ParkingSlot slots[MAX_SLOTS];
    Queue waiting_queue;
    int next_ticket_id = 1001;
    InitLot(slots);
    InitQueue(&waiting_queue);
    load_Data(slots,&waiting_queue,&next_ticket_id); // to load data from file
    
    while(1){
        printf("\n");
        printMenu();
        if (scanf("%d",&choice) != 1) {
        while (getchar()!='\n');
        //continue;
        }
        switch(choice){
            case 1:parkVehicle(slots,&waiting_queue,&next_ticket_id);
                    break;
            case 2:exitVehicle(slots,&waiting_queue,&next_ticket_id);
                    break;
            case 3:DisplayStatus(slots,&waiting_queue);
                    break;
            case 4:return 0;
            default:printf("Invalid choice\n");
        }
        
    }
    return 0;
}

