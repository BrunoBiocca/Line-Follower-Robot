
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>

const uint8_t velocidades[]={0,155,190,207,219,227,235,255};//207 es 30 rpm,219 es 40 rpm,227 es 50 rpm,235 es 60 rpm  255 es 70,6 rpm
const uint8_t aumentos[]={180,185,190,200,210,220,225,230,235,240};
volatile uint8_t indice_aumentos=0;
volatile uint8_t velocidad;
volatile uint8_t sentido;
volatile uint8_t mascaras[]={1,0b10,0b1000,0b10000};
	
const uint8_t mascara=0b00110111;
volatile int pista=0;//1 es blanco, 0 es negro 
volatile uint8_t entrada_anterior=0;
volatile int aumento=0;


void inicializar_pwm(){

	TCNT0=0;
	TCCR0A=(1 << COM0A1) | (1 << COM0B1) | (1<< WGM00); //COM0A,B1 cambia el valor del OC
	TCCR0B|= ( 1 << CS00 );
	OCR0A=0;
	OCR0B=0;
}
void inicializar_controlador(void){
	PORTB &= 0xEF;
	for(uint8_t i = 0; i < 8; i++){
		PORTD &= 0xEF;
		if((0b10000100 & (1 << i)) == 0){ //0b10000100 hacia adelante, 0b00000011 hacia atras
			PORTB &= 0xFE;
			} else{
			PORTB |= 0x01;
		}
		PORTD |= 0x10;
	}
	PORTB |= 0x10;
}
void espera_2_seg(void){
	TCCR1A=0;
	TCCR1B=0b00000101;//prescaler de 1024
	TCNT1L=0b00010010;
	TCNT1H=0b1111010;
}

void dirigir_rumbo(void){
	uint8_t entrada=PINC;
	if (pista == 0){
		entrada=~entrada;
	}
	//cambiamos la mascara y pusimos 0 en c3 (mascara=0b00110111;)
	//lo que habia en c3 lo pasamos para c5
	//si habia un 1 en c3, ahi pusimos un 0(por la masc) y en c5 un 1
	//y al reves
	//IR RECTO
	if(((entrada&mascara)==0B110011)){
		if(((entrada_anterior&mascara)==0B110011)&(indice_aumentos<sizeof(aumentos))){
			indice_aumentos++;
		}
		if(((entrada_anterior&mascara)!=0B110011)){
			indice_aumentos=0;
		}
		OCR0A=aumentos[indice_aumentos];
		OCR0B=aumentos[indice_aumentos];
	}
	//GIRAR DERECHA FUERTE
	if(((entrada&mascara)==0B110001)){
		OCR0A=170;
		OCR0B=90;
	}
	//GIRAR IZQUIERDA FUERTE
	if(((entrada&mascara)==0B010011)){
		OCR0A=90;
		OCR0B=170;
	}
	
	//GIRAR DERECHA SUAVE
	if(((entrada&mascara)==0B110101)){
		OCR0A=190;
		OCR0B=160;
	}
	
	//GIRAR IZQUIERDA SUAVE
	if(((entrada&mascara)==0B010111)){
		OCR0A=160;
		OCR0B=190;
	}
	//GIRAR 90 DERECHA
	if(((entrada&mascara)==0B110110)|((entrada&mascara)==0B110100)|((entrada&mascara)==0B110000)){
		OCR0A=190;
		OCR0B=80;
	}
	//GIRAR 90 IZQUIERDA
	if(((entrada&mascara)==0B100111)|((entrada&mascara)==0B000111)|((entrada&mascara)==0B000011)){
		OCR0A=80;
		OCR0B=190;
	}
	entrada_anterior=entrada;
	
	//si por 2 segundos no detecta linea, se apagan los motores
	if((entrada&mascara)==0b11111){
		espera_2_seg();
		while(((entrada&mascara)==0b11111)&((TIFR1&0x01)==0)){
			uint8_t entrada=PINC;
			if (pista == 0){
				entrada=~entrada;
			}
		}
		if(((TIFR1&0x01)!=0)){
			OCR0A=0;
			OCR0B=0;
			while(1){}
		}
		TIFR1=0x07;
	}
}


void espera_inicial(void){//con prescaler de 1024, la frecuencia es 15625Hz
	TCNT1L=0;//si queremos 5 segundos, son necesarios 78125 ciclos
	TCNT1H=0;//el maximo de cuenta es 65535
	TCCR1A=0;
	TCCR1B=0b00000101;//prescaler de 1024
	while((TIFR1&0x01)==0){}//mientras no se haya puesto en 1 tov1
	TIFR1=0x07;//reinicia el contador
	TCNT1L=0xd1;//faltan 12590 ciclos
	TCNT1H=0xce;//la cuenta tendria que arrancar en 52945
	while((TIFR1&0x01)==0){}
	TIFR1=0x07;
	TCCR1B=0;//si desactivo el prescaler, el contador deja de estar activo y vuelve al estado inicial
}

void detectar_pista(void){
	uint8_t entrada=PINC;
	if ((entrada&0b10001)==0b10001){//con el & limpio la entrada para que solo me interese lo que pasa
		pista=1;					//en los sensores de las puntas
	}
}

int main(void){
	DDRB = 0b00010001;
	DDRD = 0b11110000;
	PORTB = 0;
	PORTD = 0;
	DDRC=0;
	
	espera_inicial();
	detectar_pista();
	inicializar_controlador();
	inicializar_pwm();
	
	while(1){
		dirigir_rumbo();	
	}
}