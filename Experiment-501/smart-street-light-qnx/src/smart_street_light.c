#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>

#include "../include/public/rpi_gpio.h"

/* GPIO Pin Configuration */
#define LDR_GPIO GPIO17
#define PIR_GPIO GPIO27
#define LED_GPIO GPIO18

/* Sensor Logic */
#define DARK_LEVEL GPIO_HIGH
#define MOTION_LEVEL GPIO_HIGH

/* Sampling Interval */
#define SAMPLE_INTERVAL_MS 200

volatile sig_atomic_t running = 1;

/* Signal Handler */
void handle_signal(int sig)
{
    (void)sig;
    running = 0;
}

int main(void)
{
    int ldr_level = GPIO_LOW;
    int pir_level = GPIO_LOW;
    int led_state = GPIO_LOW;

    struct timespec delay;

    delay.tv_sec = 0;
    delay.tv_nsec = SAMPLE_INTERVAL_MS * 1000000L;

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    printf("\nInitializing Smart Street Light System...\n");

    if (rpi_gpio_setup_pull(
            LDR_GPIO,
            GPIO_IN,
            GPIO_PUD_OFF) != GPIO_SUCCESS)
    {
        printf("LDR initialization failed!\n");
        return EXIT_FAILURE;
    }

    if (rpi_gpio_setup_pull(
            PIR_GPIO,
            GPIO_IN,
            GPIO_PUD_DOWN) != GPIO_SUCCESS)
    {
        printf("PIR initialization failed!\n");
        rpi_gpio_cleanup();
        return EXIT_FAILURE;
    }

    if (rpi_gpio_setup(
            LED_GPIO,
            GPIO_OUT) != GPIO_SUCCESS)
    {
        printf("LED initialization failed!\n");
        rpi_gpio_cleanup();
        return EXIT_FAILURE;
    }

    if (rpi_gpio_output(
            LED_GPIO,
            GPIO_LOW) != GPIO_SUCCESS)
    {
        printf("LED initialization failed!\n");
        rpi_gpio_cleanup();
        return EXIT_FAILURE;
    }

    printf("LDR initialized on GPIO17.\n");
    printf("PIR initialized on GPIO27.\n");
    printf("LED initialized on GPIO18.\n");

    printf("\nMonitoring Started Successfully!\n");

    while (running)
    {
        if (rpi_gpio_input(LDR_GPIO, &ldr_level) != GPIO_SUCCESS)
        {
            printf("LDR read error!\n");
            rpi_gpio_output(LED_GPIO, GPIO_LOW);
            nanosleep(&delay, NULL);
            continue;
        }

        if (rpi_gpio_input(PIR_GPIO, &pir_level) != GPIO_SUCCESS)
        {
            printf("PIR read error!\n");
            rpi_gpio_output(LED_GPIO, GPIO_LOW);
            nanosleep(&delay, NULL);
            continue;
        }

        if (ldr_level == DARK_LEVEL &&
            pir_level == MOTION_LEVEL)
        {
            led_state = GPIO_HIGH;
        }
        else
        {
            led_state = GPIO_LOW;
        }

        if (rpi_gpio_output(LED_GPIO, led_state) != GPIO_SUCCESS)
        {
            printf("LED control error!\n");
        }

        printf("\033[2J\033[H");
        printf("========================================\n");
        printf("       SMART AUTOMATIC STREET LIGHT\n");
        printf("========================================\n\n");

        printf("Operating System : QNX Neutrino\n");
        printf("Hardware         : Raspberry Pi 4\n");
        printf("Control Mode     : AUTOMATIC\n\n");

        printf("----------------------------------------\n");
        printf("              SENSOR STATUS\n");
        printf("----------------------------------------\n");

        printf("LDR GPIO17       : %s\n",
               ldr_level == GPIO_HIGH ? "HIGH" : "LOW");

        printf("PIR GPIO27       : %s\n",
               pir_level == GPIO_HIGH ? "HIGH" : "LOW");

        printf("Light Condition  : %s\n",
               ldr_level == DARK_LEVEL ? "DARK" : "BRIGHT");

        printf("Motion Status    : %s\n",
               pir_level == MOTION_LEVEL ?
               "DETECTED" : "NOT DETECTED");

        printf("----------------------------------------\n");
        printf("              OUTPUT STATUS\n");
        printf("----------------------------------------\n");

        printf("STREET LIGHT     : %s\n",
               led_state == GPIO_HIGH ? "ON" : "OFF");

        printf("----------------------------------------\n");
        printf("Sampling Interval: 200 ms\n");
        printf("Press Ctrl+C to stop.\n");
        printf("========================================\n");

        fflush(stdout);

        nanosleep(&delay, NULL);
    }

    printf("\nStopping Street Light System...\n");

    rpi_gpio_output(LED_GPIO, GPIO_LOW);
    rpi_gpio_cleanup();

    printf("LED switched OFF.\n");
    printf("GPIO resources released.\n");
    printf("System stopped successfully.\n");

    return EXIT_SUCCESS;
}
