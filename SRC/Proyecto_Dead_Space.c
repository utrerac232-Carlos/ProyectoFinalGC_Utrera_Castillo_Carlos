#include<stdio.h>
#include<raylib.h> 
#include<math.h>
#include<stdbool.h>//Para mas tecnicismo con las variables booleanas 

//raygui: Para la interfaz grafica (vidas, vida jefe y escudo)
//DATOS DE LA VENTANA
#define W_ANCHO 800 
#define W_ALTO 600 	
//DATOS DEL ESCUDO 
#define DURACION 3.0f
#define ENFRIAMIENTO 15.0f 	//Tiempo de recarga 
#define RADIO 42.0f	//Radio que abarcara el escudo


//DATOS DE LA NAVE
typedef struct nave{
	int vida;
	int disparo;
	float vel_disparo;
	float movimiento;
	//Coordenadas de posicion
	float x;
	float y;
	//Coordenadas de desplazamiento
	float dx;
	float dy;
	//Tamaño del modelo
	float ancho;
	float alto;
}Nave;

//DATOS DE LA BALA
typedef struct bala{
	bool activo;
	//Coordenadas de posicion
	float x;
	float y;
	//Coordenadas de desplazamiento
	float dx;
	float dy;
	float velocidad;
	//Tamaño del modelo
	float ancho;
	float alto;
}Bala;

//DATOS ALIEN VERDE 
typedef struct verde{
	int vida;
	//Coordenadas de posicion
	float x;
	float y;
	//Coordenadas de desplazamiento
	float dx;
	float dy;
	float movimiento;
	//Tamaño del modelo
	float ancho;
	float alto;
};

//DATOS ALIEN AZUL
typedef struct azul{
	//Estado del alien
	int vida;
	bool activo;
	//Casilla de la que se va a lanzar
	float casilla;
	//Coordenadas de posicion
	float x;
	float y;
	//Coordenadas de desplazamiento
	float dx;
	float dy;
	float movimiento;
	//Tamaño del modelo
	float ancho;
	float alto;
}Azul; 

//DATOS ALIEN AMARILLO
typedef struct amarillo{
	//Estado del alien
	int vida;
	bool activo;
	//Coordenadas de posicion
	float x;
	float y;
	//Coordenadas de desplazamiento
	float dx;
	float dy;
	//Mecanicas del disparo
	int disparo; 
	float vel_disparo;
	float t_disparo;
	float movimiento;
	//Tamaño del modelo
	float ancho;
	float alto;		
}Amarillo;

//DATOS DEL JEFE
typedef struct jefe{
	int vida;
	float movimiento;
	int ataque; //Ataque aleatorio del jefe
	//Coordenadas de posicion
	float x;
	float y;
	//Coordenadas de desplazamiento
	float dx;
	float dy;
	//Tamaño del modelo
	float ancho;
	float alto;
}Jefe;

//Creamos un Struct de TOOOOODAS las texturas, para que este bien ordenadito
typedef texturas{
	Texture2D nave;
	Texture2D alien_verde;
	Texture2D alien_azul;
	Texture2D alien_amarillo;
	Texture2D jefe;
}Texturas;

void cargar_texturas();
void descargar_texturas(Textura *t);
void dimensiones(Texturas *t, Nave *player, Verde *verde, Azul *azul,
	Amarillo *amarillo, Jefe *jefe);
void start_game();

int main(int argc, char const *argv[]){
	InitWindow(W_ANCHO,W_ALTO, 'Proyecto dead Space');
	SetTargetFPS(60); //Establecemos a que FPS ira el juego

	//Cargamos la texturas despues de Init Window y antes de empezar el juego
	Texturas t = cargarTexturas();
	Nave player = {0};
	Azul azul = {0};
	Amarillo amarillo = {0};
	Verde verde = {0};
	Jefe jefe = {0};

	dimensiones(&t, &player,&verde,&azul,&amarillo,&jefe);

	return 0;
}

void cargarTexturas(){
	Texturas juego = {0}; //Arreglo que tendrá las texturas del juego
	t.nave = LoadTexture("Nave.png");
	t.alien_verde = LoadTexture("Alien_azul.png");
	t.alien_azul = LoadTexture("Alien_azul.png");
	t.alien_amarillo = LoadTexture("Alien_amarillo.png");
	t.jefe= LoadTexture("Jefe.png");
}

void descargar_texturas(Textura *t){
	UnloadTexture(t.nave);
	UnloadTexture(t.alien_verde);
	UnloadTexture(t.alien_azul);
	UnloadTexture(t.alien_amarillo);
	UnloadTexture(t.jefe);
}

void start_game(){
	while(!WindowShouldClose());
}

void dimensiones(Texturas *t, Nave *player, Verde *verde, Azul *azul,
	Amarillo *amarillo, Jefe *jefe){
	float escalaNave;
	float escalaAlien;
	float escalaJefe;

	//Dimensiones de la nave principal
	player->ancho = t->nave.ancho * escalaNave; 
	player->alto = t->nave.alto * escalaNave;
	//Dimensiones de los aliens
	azul->ancho = t->alien_azul.ancho * escalaAlien;
	azul->alto = t->alien_azul.alto * escalaAlien;

	amarillo->ancho = t->alien_azul.ancho * escalaAlien;
	amarillo->alto = t->alien_amarillo.alto * escalaAlien;

	verde->ancho = t->alien_verde.ancho * escalaAlien;
	verde->alto = t->alien_verde.alto * escalaAlien;

	//Dimensiones del jefe 
	jefe->ancho = t->jefe.ancho * escalaJefe;
	jefe->alto = t->jefe.alto * escalaJefe;
}
