#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "ssd1306.h"
#include "morse.h"   
#include "shift_register.h" 
#include <string.h>  


#define led1 4
#define led2 16     
#define zujalica 17  
#define tipkalo 5

#define I2C_MASTER_SCL_IO 22
#define I2C_MASTER_SDA_IO 21
#define I2C_MASTER_NUM I2C_NUM_0

ssd1306_handle_t oled_dev = NULL;

void inicijaliziraj_oled(void) {
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 400000,
    };
    i2c_param_config(I2C_MASTER_NUM, &conf);
    i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);

    oled_dev = ssd1306_create(I2C_MASTER_NUM, SSD1306_I2C_ADDRESS);
    ssd1306_clear_screen(oled_dev, 0);
    
    ssd1306_draw_string(oled_dev, 0, 0, (const uint8_t *)"Morseov Kod:", 12, 1);
    ssd1306_refresh_gram(oled_dev);
}

void odsviraj_i_prikazi_morse(const char *kod) {
    if (kod == NULL) return;

    int x_pozicija = 0;
    ssd1306_draw_string(oled_dev, 0, 14, (const uint8_t *)"          ", 12, 1);

    for (int i = 0; kod[i] != '\0'; i++) {
        char simbol[2] = {kod[i], '\0'};
        ssd1306_draw_string(oled_dev, x_pozicija, 14, (const uint8_t *)simbol, 12, 1);
        ssd1306_refresh_gram(oled_dev);
        x_pozicija += 8; 

        if (kod[i] == '.') {
            gpio_set_level(led1, 1);
            gpio_set_level(zujalica, 1);
            posalji_u_shift_registar(0x01);
            vTaskDelay(150 / portTICK_PERIOD_MS); 
        } else if (kod[i] == '-') {
            gpio_set_level(led2, 1);
            gpio_set_level(zujalica, 1);
            posalji_u_shift_registar(0x02);
            vTaskDelay(500 / portTICK_PERIOD_MS); 
        }

        gpio_set_level(led1, 0);
        gpio_set_level(led2, 0);
        gpio_set_level(zujalica, 0);
        posalji_u_shift_registar(0x00);

        vTaskDelay(150 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    gpio_reset_pin(led1);
    gpio_reset_pin(led2);
    gpio_reset_pin(zujalica);
    gpio_reset_pin(tipkalo);

    gpio_set_direction(led1, GPIO_MODE_OUTPUT);
    gpio_set_direction(led2, GPIO_MODE_OUTPUT);
    gpio_set_direction(zujalica, GPIO_MODE_OUTPUT); 
    gpio_set_direction(tipkalo, GPIO_MODE_INPUT);
    gpio_set_pull_mode(tipkalo, GPIO_PULLUP_ONLY);

    inicijaliziraj_oled();
    inicijaliziraj_shift_registar(); 

    uint32_t vrijeme_pocetka = 0;
    bool vec_je_bio_pritisnut = false;
    int trenutni_x = 0;

    gpio_set_level(led1, 0);
    gpio_set_level(led2, 0);
    gpio_set_level(zujalica, 0);

    char morse_buffer[10] = {0}; 
    int buffer_indeks = 0;
    uint32_t vrijeme_zadnjeg_pritiska = 0;
    bool slovo_ceka_prijevod = false;

    static bool nova_rijec_zapocela = false;
    static bool razmak_napravljen = false;
    static bool zadnji_unos_bio_serial = false; 
    
    int trenches_x_rucno = 0;
    int trenutni_x_rucno = 0;
    int trenutni_x_serial = 0;

    printf("Sustav spreman. Osluškujem tipkalo i Serial Monitor...\n");

    while(true){
        int trenutno_stanje = gpio_get_level(tipkalo);

        int primljeni_znak = fgetc(stdin);
        if (primljeni_znak != EOF) { 
            char c = (char)primljeni_znak;

            if (c == '\n' || c == '\r') {
                printf("\n--- Kraj poruke ---\n");
                fflush(stdout);
                nova_rijec_zapocela = true; 
            } 
            else if (primljeni_znak == 8 || primljeni_znak == 127) {
                if (trenutni_x_serial > 0) {
                    trenutni_x_serial -= 8; 
                    ssd1306_draw_string(oled_dev, trenutni_x_serial, 30, (const uint8_t *)" ", 12, 1);
                    ssd1306_refresh_gram(oled_dev);
                    printf("\b \b");
                    fflush(stdout);
                }
            }
            else if (c == ' ') {
                printf(" "); 
                fflush(stdout);
                trenutni_x_serial += 8; 
                if (trenutni_x_serial > 120) trenutni_x_serial = 0;
            } 
            else {
                if (trenutni_x_serial == 0) {
                    ssd1306_draw_string(oled_dev, 0, 30, (const uint8_t *)"                ", 12, 1);
                }

                printf("%c", c);
                fflush(stdout);

                const char *kod = slovo_u_morse(c);
                if (kod != NULL) {
                    char oled_ispis[2] = {c, '\0'};
                    ssd1306_draw_string(oled_dev, trenutni_x_serial, 30, (const uint8_t *)oled_ispis, 12, 1);
                    odsviraj_i_prikazi_morse(kod);
                    trenutni_x_serial += 8; 
                    if (trenutni_x_serial > 120) trenutni_x_serial = 0;
                }
                zadnji_unos_bio_serial = true; 
            }
            vrijeme_zadnjeg_pritiska = xTaskGetTickCount();
        }

        if (trenutno_stanje == 0) {
            if (vec_je_bio_pritisnut == false) {
                vrijeme_pocetka = xTaskGetTickCount(); 
                vec_je_bio_pritisnut = true;
            }
            gpio_set_level(led1, 0);
            gpio_set_level(led2, 0);
            gpio_set_level(zujalica, 1);
        }

        else if (trenutno_stanje == 1 && vec_je_bio_pritisnut == true) {
            gpio_set_level(zujalica, 0); 
            
            uint32_t trajanje_ms = (xTaskGetTickCount() - vrijeme_pocetka) * portTICK_PERIOD_MS;
            vec_je_bio_pritisnut = false; 

            if (zadnji_unos_bio_serial || nova_rijec_zapocela) {
                printf(" ");
                fflush(stdout);

                ssd1306_draw_string(oled_dev, 0, 46, (const uint8_t *)"                ", 12, 1);
                ssd1306_refresh_gram(oled_dev);
                trenutni_x_rucno = 0; 
                
                zadnji_unos_bio_serial = false; 
                nova_rijec_zapocela = false; 
            }

            if (trenutni_x > 120) {
                ssd1306_draw_string(oled_dev, 0, 14, (const uint8_t *)"          ", 12, 1);
                trenutni_x = 0;
            }

            if (trajanje_ms >= 500) {
                gpio_set_level(led2, 1); 
                posalji_u_shift_registar(0x02); 

                ssd1306_draw_string(oled_dev, trenutni_x, 14, (const uint8_t *)"-", 12, 1);
                ssd1306_refresh_gram(oled_dev);
                trenutni_x += 8;

                if (buffer_indeks < 9) {
                    morse_buffer[buffer_indeks++] = '-';
                    morse_buffer[buffer_indeks] = '\0';
                    vrijeme_zadnjeg_pritiska = xTaskGetTickCount();
                    slovo_ceka_prijevod = true;
                    razmak_napravljen = false; 
                }

                vTaskDelay(300 / portTICK_PERIOD_MS); 
                gpio_set_level(led2, 0);
                posalji_u_shift_registar(0x00);              
            } 
            else if (trajanje_ms > 20) { 
                gpio_set_level(led1, 1); 
                posalji_u_shift_registar(0x01); 

                ssd1306_draw_string(oled_dev, trenutni_x, 14, (const uint8_t *)".", 12, 1);
                ssd1306_refresh_gram(oled_dev);
                trenutni_x += 8;

                if (buffer_indeks < 9) {
                    morse_buffer[buffer_indeks++] = '.';
                    morse_buffer[buffer_indeks] = '\0';
                    vrijeme_zadnjeg_pritiska = xTaskGetTickCount();
                    slovo_ceka_prijevod = true;
                    razmak_napravljen = false; 
                }

                vTaskDelay(300 / portTICK_PERIOD_MS); 
                gpio_set_level(led1, 0);
                posalji_u_shift_registar(0x00);              
            }
        }

        if (slovo_ceka_prijevod && (xTaskGetTickCount() - vrijeme_zadnjeg_pritiska) * portTICK_PERIOD_MS > 2000) {
            char konacno_slovo = morse_u_slovo(morse_buffer);

            printf("%c", konacno_slovo);
            fflush(stdout); 

            char oled_ispis[2] = {konacno_slovo, '\0'};
            ssd1306_draw_string(oled_dev, trenutni_x_rucno, 46, (const uint8_t *)oled_ispis, 12, 1);
            
            ssd1306_draw_string(oled_dev, 0, 14, (const uint8_t *)"          ", 12, 1);
            ssd1306_refresh_gram(oled_dev);
            
            trenutni_x = 0; 
            trenutni_x_rucno += 8; 
            if (trenutni_x_rucno > 120) trenutni_x_rucno = 0;

            memset(morse_buffer, 0, sizeof(morse_buffer));
            buffer_indeks = 0;
            slovo_ceka_prijevod = false;

            vrijeme_zadnjeg_pritiska = xTaskGetTickCount(); 
        }

        if (!slovo_ceka_prijevod && buffer_indeks == 0) {
            uint32_t proteklo_ms = (xTaskGetTickCount() - vrijeme_zadnjeg_pritiska) * portTICK_PERIOD_MS;

            if (proteklo_ms > 4000 && !razmak_napravljen && trenutni_x_rucno > 0) {
                printf(" "); 
                fflush(stdout);

                trenutni_x_rucno += 8; 
                if (trenutni_x_rucno > 120) trenutni_x_rucno = 0;

                razmak_napravljen = true; 
            }

            if (proteklo_ms >= 60000 && (trenutni_x_rucno > 0 || trenutni_x_serial > 0)) {
                if (razmak_napravljen) {
                    printf("\b.\n"); 
                } else {
                    printf(".\n");
                }
                fflush(stdout);

                ssd1306_clear_screen(oled_dev, 0);
                ssd1306_draw_string(oled_dev, 0, 0, (const uint8_t *)"Morseov Kod:", 12, 1);
                ssd1306_refresh_gram(oled_dev);

                trenutni_x_rucno = 0;
                trenutni_x_serial = 0;
                trenutni_x = 0;
                razmak_napravljen = false;
                nova_rijec_zapocela = false;
                zadnji_unos_bio_serial = false; 

                vrijeme_zadnjeg_pritiska = xTaskGetTickCount();
            }
        }

        vTaskDelay(10 / portTICK_PERIOD_MS); 
    }
}