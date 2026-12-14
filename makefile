parking_mgmt:main.o Display_slot_Details.o exit_vehicle.o Initializations.o park_vehicle.o
	gcc main.o Display_slot_Details.o exit_vehicle.o Initializations.o park_vehicle.o -o parking_mgmt
main.o:main.c
	gcc -c main.c
Display_slot_Details.o:Display_slot_Details.c
	gcc -c Display_slot_Details.c
exit_vehicle.o:exit_vehicle.c
	gcc -c exit_vehicle.c
Initializations.o:Initializations.c
	gcc -c Initializations.c
park_vehicle.o:park_vehicle.c
	gcc -c park_vehicle.c
