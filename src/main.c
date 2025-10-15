#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/display/mb_display.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

#define APIN   14
#define BPIN   23

static const struct mb_image multi_imag[] = {
    MB_IMAGE({0,1,0,1,0},{0,1,0,1,0},{0,0,0,0,0},{0,1,1,1,0},{1,0,0,0,1}),
    MB_IMAGE({0,1,0,1,0},{0,1,0,1,0},{0,0,0,0,0},{1,0,0,0,1},{0,1,1,1,0}),
    MB_IMAGE({0,1,0,1,0},{0,1,0,1,0},{0,0,0,0,0},{1,1,1,1,1},{0,0,0,0,0}),
    MB_IMAGE({0,1,0,1,0},{0,1,0,1,0},{0,0,0,0,0},{0,1,1,1,0},{0,1,1,1,0}),
    MB_IMAGE({0,0,0,0,0},{1,1,0,1,1},{0,0,0,0,0},{1,1,1,1,1},{0,0,0,0,0}),
};

#define NUM_IMGS 5

unsigned int contador = 0;

static const struct device *gpio0;
static struct gpio_callback bA_cb;
static struct gpio_callback bB_cb;
unsigned int imagx = 0;

// ISR para botón A (avance)
void bA_ISR(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {
    contador++;
}

// ISR para botón B (retroceso)
void bB_ISR(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {

    if (contador == 0)
    {
        contador = NUM_IMGS - 1;
    }
    else
    {
        contador--;
    }
}

int main(void)
{
    struct mb_display *disp = mb_display_get();
    gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));
    gpio_pin_configure(gpio0, APIN, GPIO_INPUT | GPIO_PULL_UP);
    gpio_pin_configure(gpio0, BPIN, GPIO_INPUT | GPIO_PULL_UP);
    gpio_pin_interrupt_configure(gpio0, APIN, GPIO_INT_EDGE_TO_INACTIVE);
    gpio_pin_interrupt_configure(gpio0, BPIN, GPIO_INT_EDGE_TO_INACTIVE);
    gpio_init_callback(&bA_cb, bA_ISR, BIT(APIN));
    gpio_add_callback(gpio0, &bA_cb);
    gpio_init_callback(&bB_cb, bB_ISR, BIT(BPIN));
    gpio_add_callback(gpio0, &bB_cb);

    mb_display_print(disp, MB_DISPLAY_MODE_SCROLL, 1*MSEC_PER_SEC, "BIENVENIDOS");
    k_msleep(11000);

    while(1)
    {
        imagx = contador % NUM_IMGS;
        mb_display_image(disp, MB_DISPLAY_MODE_SINGLE, 100, &multi_imag[imagx], 1);
        k_msleep(100);
    }
    return 0;
}

	

