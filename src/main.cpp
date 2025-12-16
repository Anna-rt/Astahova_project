#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/cm3/nvic.h>

#include "../inc/time_setup.hpp"
#include "../inc/LiquidCrystalSTM.hpp"

#define BAUD_RATE (9600)
#define M0	GPIO0//портВ  
#define M1	GPIO1

#define lcd_en GPIO15
#define lcd_rs GPIO14





#define lcd_d4 GPIO5
#define lcd_d5 GPIO6
#define lcd_d6 GPIO7
#define lcd_d7 GPIO8

//данные приходят, мы их выводим, но на дисплее не отражаются. Но на дисплей символы можем выводить
//uint8_t pkg_recieved = 0; //флаг - пакет получен
//uint8_t radio_ready = 0; //флаг - пакет получен
//выводит толькл клгда много сообщений

//ИНИЦИАЛИЗАЦИЯ ДИСПЛЕЯ


volatile uint8_t data;
// volatile uint8_t rx;
// ПРЕРЫВАНИЕ
void usart2_isr(void)
{
     if (usart_get_flag(USART2, USART_FLAG_RXNE)) {
	data =  (uint8_t)(usart_recv(USART2)); //в data записываются пришедшие данные
     
        // if(radio_ready == 1){
        //    data = rx;
        //    data = 'b';
    
        usart_send_blocking(USART3,data);
        // lcd.write(data);
        }
        //    pkg_recieved =1;
          

        // data ='b';
        
        
	}	





void clock_setup(void); 
void gpio_setup(void);
void usart2_setup(void);
void usart3_setup(void);




int main() {
	clock_setup();
    gpio_setup();
	usart2_setup();
	usart3_setup();
    timer2_setup();
    timer3_setup();
    

	gpio_set(GPIOB, M0);
	gpio_set(GPIOB, M1);

	for(volatile uint32_t i =0; i < 2'000'00; i +=2); //задержка 200мс

	usart_send_blocking(USART2,0xC0);
	usart_send_blocking(USART2,0x00);
    usart_send_blocking(USART2,0x00);
    usart_send_blocking(USART2,0x18); //скорость
	usart_send_blocking(USART2,0x06); //канал
    usart_send_blocking(USART2,0x44);

	for(volatile uint32_t i =0; i < 2'000'00; i +=2);

	gpio_clear(GPIOB, M0);
	gpio_clear(GPIOB, M1);

   LiquidCrystal lcd(lcd_rs, lcd_en, lcd_d4, lcd_d5, lcd_d6, lcd_d7);
	lcd.begin(16,2,0x00);//инициализаци     
    lcd.setCursor(0,0);
    lcd.clear();
    // radio_ready =1;

    // lcd.write('H');
    // lcd.write('e');
    // lcd.write('y');
    // lcd.write('!');
   

    while(true){
      // выводим данные из data
        // lcd.clear();
        // if(pkg_recieved == 1){
            lcd.write(data);
        //    pkg_recieved =0;
        }
	}







void clock_setup(void){
    // rcc_clock_setup_pll(&rcc_hse_16mhz_3v3[RCC_CLOCK_3V3_84MHZ]);

    // Включаем тактирование для GPIOA, GPIOB и USART1, USART2
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOD);
    rcc_periph_clock_enable(RCC_USART3);
    rcc_periph_clock_enable(RCC_USART2);


}

void gpio_setup(void){
    //для M0 M1
    gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, M0 | M1);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE ,GPIO15|GPIO14|GPIO13|GPIO12);
   
    //для светодиода
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE,GPIO1);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE,GPIO15|GPIO14);
    // gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO1);
    // USART3: PB10 (TX), PB11 (RX) - для общения с ПК
    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO10 | GPIO11);
    gpio_set_af(GPIOB, GPIO_AF7, GPIO10 | GPIO11);
    
    // USART2: PA2 (TX), PA3 (RX) - для общения с E32
    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2|GPIO3);
    gpio_set_af(GPIOA, GPIO_AF7, GPIO2|GPIO3); // AF7 для USART2 на этих пинах
    

    //дисплей
	  gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE, lcd_rs);
	  gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE, lcd_en);
	  gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE, lcd_d4);
	  gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE, lcd_d5);
	  gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE, lcd_d6);
	  gpio_mode_setup(GPIOB, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE, lcd_d7);
}


void usart2_setup(void){ //для общения с модулем
      // Настройка USART2
    usart_set_baudrate(USART2, 9600);
    usart_set_databits(USART2, 8);
    usart_set_stopbits(USART2, USART_STOPBITS_1);
    usart_set_mode(USART2, USART_MODE_TX_RX);
    usart_set_parity(USART2, USART_PARITY_NONE);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);

    //активируем перрывания по приёму данных в UART2
  	usart_enable_rx_interrupt(USART2);
    nvic_enable_irq(NVIC_USART2_IRQ);
    nvic_set_priority(NVIC_USART2_IRQ, 0);
    
    // Включаем USART2
    usart_enable(USART2);
    

}
void usart3_setup(void){ //для общения с ПК
     // Настройка USART3
    usart_set_baudrate(USART3, 9600);
    usart_set_databits(USART3, 8);
    usart_set_stopbits(USART3, USART_STOPBITS_1);
    usart_set_mode(USART3, USART_MODE_TX_RX);
    usart_set_parity(USART3, USART_PARITY_NONE);
    usart_set_flow_control(USART3, USART_FLOWCONTROL_NONE);
    
    // Включаем USART3
    usart_enable(USART3);
}