#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


typedef enum
{
    STATE_IDLE,
    STATE_FILL,
    STATE_WASH,
    STATE_DRAIN,
    STATE_RINSE,
    STATE_SPIN,
    STATE_DONE
} washing_state_t;


int start_button = 0;
int water_full = 0;
int timer_done = 0;


washing_state_t current_state = STATE_IDLE;

void stop_machine ()
{
	char input = getchar ();
	if (input == 'o'|| input == 'O'){
		printf ("Machine stopped ");
		exit (0);
	}

}

void washing_machine_fsm(void)
{
    switch (current_state)
    {
        case STATE_IDLE:
            printf("\nSTATE: IDLE");
            if (start_button)
            {
            	stop_machine ();
                printf("\nStart button pressed\n");
                start_button = 0;
                current_state = STATE_FILL;
            }
            break;

        case STATE_FILL:
            printf("\nSTATE: FILLING WATER");
            if (water_full)
            {

                printf("\nWater level reached\n");
                water_full = 0;
                current_state = STATE_WASH;
            }
            break;

        case STATE_WASH:
            printf("\nSTATE: WASHING");
            if (timer_done)
            {
                printf("\nWashing completed\n");
                timer_done = 0;
                current_state = STATE_DRAIN;
            }
            break;

        case STATE_DRAIN:
            printf("\nSTATE: DRAINING");
            if (timer_done)
            {
                printf("\nDraining completed\n");
                timer_done = 0;
                current_state = STATE_RINSE;
            }
            break;

        case STATE_RINSE:
            printf("\nSTATE: RINSING");
            if (timer_done)
            {
                printf("\nRinsing completed\n");
                timer_done = 0;
                current_state = STATE_SPIN;
            }
            break;

        case STATE_SPIN:
            printf("\nSTATE: SPINNING");
            if (timer_done)
            {
                printf("\nSpinning completed\n");
                timer_done = 0;
                current_state = STATE_DONE;
            }
            break;

        case STATE_DONE:
            printf("\nSTATE: DONE");
            printf("\nWashing completed\n");
            current_state = STATE_IDLE;
            break;
    }
}

int main()
{
    printf("=== Washing Machine FSM Simulation ===");
    printf("\nPress ENTER to TURN ON ");
    printf("\nPress O to TURN OFF \n");

    while (1)
    {

        if (current_state == STATE_IDLE)
            start_button = 1;
        else if (current_state == STATE_FILL)
            water_full = 1;
        else
            timer_done = 1;

        washing_machine_fsm();
        sleep (2);
    }

    return 0;
}
