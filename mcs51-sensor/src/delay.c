/* 
 * Uncalibrated Delay
 * Steve Buer, N7MKO
 * Olympic College
 */

void delay_ms(unsigned int ms)
{                       
        unsigned int i, j;
                        
        for (i = 0; i < ms; i++)
                for (j = 0; j < 120; j++);
}               

