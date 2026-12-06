#include<stdio.h>
#include<raylib.h> 
#include<math.h>
#include<stdbool.h> //Para mas tecnicismo con las variables booleanas 
#include<time.h> //Libreria para poder medir el tiempo y variables aleatorias

//raygui: Para la interfaz grafica (vidas, vida jefe y escudo)
//DATOS DE LA VENTANA
#define W_ANCHO 600 
#define W_ALTO 800 	
//DATOS DEL ESCUDO 
#define DURACION 3.0f
#define ENFRIAMIENTO 15.0f 	//Tiempo de recarga 
#define RADIO 42.0f	//Radio que abarcara el escudo
#define escudo false;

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
	//Movimiento del alien y RG izquierdo o derecho
	float dx;
	float dy;
	float dir_x; //Para saber si sale de la izquierda o derecha
	float velocidad;
	//Tamaño del modelo
	float ancho;
	float alto;
};

//DATOS ALIEN AZUL
typedef struct azul{
	//Estado del alien
	bool activo;
	bool bolita;//Me encanta ese nombre, digo, define cuando el alien azul se hace bolita
	//Casilla de la que se va a lanzar
	float casilla; //Guarda a que casilla se va a lanzar

	//Coordenadas de posicion
	float x;
	float y;
	//Coordenadas de desplazamiento
	float dx;
	float dy;
	float dir_x; //Define donde aparece, esta vez, no solo aparecera en los bordes
	float velocidad;
	float vel_bolita; //Velocidad cuando se hace bolita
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
	//Movimiento del alien y RNG izquierdo o derecho
	float dx;
	float dy;
	float velocidad;
	float dir_x; 
	//Mecanicas del disparo
	int disparo; 
	float vel_disparo;
	float t_disparo; //Tiempo que se lleva sin disparar
	float intervalo; //Intervalo de tiempo en el que el alien dispara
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
typedef struct texturas{
	//Sprites de la nave
	Texture2D nave_1;
    Texture2D nave_2;
    Texture2D nave_bala;
    Texture2D nave_disparo;
    Texture2D nave_lose1;
    Texture2D nave_lose2;
    Texture2D nave_lose3;
    Texture2D nave_off;
    Texture2D nave_escudo;
    Texture2D nave_escudo_disparo;
	
	//Sprites del alien verde
	Texture2D verde_1;
    Texture2D verde_2;

	//Sprites del alien azul
	Texture2D azul_1;
    Texture2D azul_2;
    Texture2D azul_bolita;

	//Sprites del alien amarillo
	Texture2D amarillo_1;
    Texture2D amarillo_2;
    Texture2D amarillo_bala;

	//Sprites del jefe
	Texture2D jefe;

	//Fondos
	Texture2D fondo_azul;
	Texture2D fondo_rojo;
}Texturas;

typedef struct audio{
    //Música de fondo
    Music musica_fondo;
    Music musica_combate;
    Music musica_jefe;

    //Efectos de sonido
    Sound impacto_disparo;
    Sound jefe_eliminacion;
    Sound nave_disparo;
    Sound risa_jefe;
}Audio;

//Texturas y dimensiones
void cargar_texturas();
void liberar_texturas(Texturas *t);
void dimensiones(Texturas *t, Nave *player, Verde *verde, Azul *azul,
	Amarillo *amarillo, Jefe *jefe);

//Musica y sonidos 
AudioJuego cargar_audio();
void descargar_audio(AudioJuego *a);

//FUNCIONES PRINCIPALES DEL JUEGO
void start_game();
//Movimiento de la nave y los enemigos
void mover_nave(Nave *player, float dt);
void mover_alien_verde(Verde *alien);
void mover_alien_azul(Azul *alien);
void mover_alien_amarillo(Amarillo *alien);
//Animaciones de la nave y los enemigos 
void animar_nave();
void animar_verde();
void animar_azul();
void animar_amarillo();
//Hibotx de la nave y los enemigos
Rectangle hitbox_nave();
Rectangle hitbox_verde();
Rectangle hitbox_azul();
Rectangle hitbox_amarillo();


int main(int argc, char const *argv[]){
	InitWindow(W_ANCHO,W_ALTO, "Proyecto Dead Space");
	InitAudioDevice(); //Inicializamos el dispositivo de audio
	SetTargetFPS(60); //Establecemos a que FPS ira el juego

//Cargamos texturas y audio despues de Init Window y antes de empezar el juego
	Texturas t = cargar_texturas();
	AudioJuego a = cargar_audio();

	Nave player = {0};
	Azul azul = {0};
	Amarillo amarillo = {0};
	Verde verde = {0};
	Jefe jefe = {0};

	dimensiones(&t, &player,&verde,&azul,&amarillo,&jefe);

	//Liberamos todo antes de cerrar 
	descargar_audio(&audio);
	descargar_texturas(&t);

	CloseAudioDevice(); //Finalizamos el dispositivo de audio
	CloseWindow();

	return 0;
}


//Lee imagenes desde el disco, crea texturas y memoria en la VRAM y devuelve 
//un Texture2D 
void cargar_texturas(){
	Texturas t = {0}; //Arreglo que tendrá las texturas del juego
	//Texturas de la nave
	t.nave_1 = LoadTexture("Nave/N_1.png");
    t.nave_2 = LoadTexture("Nave/N_2.png");
    t.nave_bala = LoadTexture("Nave/N_bala.png");
    t.nave_disparo = LoadTexture("Nave/N_disparo.png");
    t.nave_lose1 = LoadTexture("Nave/N_lose1.png");
    t.nave_lose2 = LoadTexture("Nave/N_lose2.png");
    t.nave_lose3 = LoadTexture("Nave/N_lose3.png");
    t.nave_off = LoadTexture("Nave/N_off.png");
    t.nave_escudo = LoadTexture("Nave/NE.png");
    t.nave_escudo_disparo = LoadTexture("Nave/NE_disparo.png");

    //Texturas del alien verde
    t.verde_1 = LoadTexture("Alien_Verde/G_1.png");
    t.verde_2 = LoadTexture("Alien_Verde/G_2.png");
    
    //Texturas del alien azul 
    t.azul_1 = LoadTexture("Alien_Azul/B_1.png");
    t.azul_2 = LoadTexture("Alien_Azul/B_2.png");
    t.azul_bolita = LoadTexture("Alien_Azul/B_bolita.png");
    
    //Texturas del alien amarillo
    t.amarillo_1 = LoadTexture("Alien_Amarillo/Y_1.png");
    t.amarillo_2 = LoadTexture("Alien_Amarillo/Y_2.png");
    t.amarillo_bala = LoadTexture("Alien_Amarillo/Y_bala.png");

    //Fondos
    t.fondo_azul = LoadTexture("Fondos/Azul.png");
    t.fondo_rojo = LoadTexture("Fondos/Rojo.png");

    return t;
}

// Libera la memoria de las texturas cargadas
void liberar_texturas(Texturas *t){
	//Verificamos si hay texturas por liberar
	if(t == NULL) return;
	//Liberamos texturas de la nave
	UnloadTexture(t->nave_1);
    UnloadTexture(t->nave_2);
    UnloadTexture(t->nave_bala);
    UnloadTexture(t->nave_disparo);
    UnloadTexture(t->nave_lose1);
    UnloadTexture(t->nave_lose2);
    UnloadTexture(t->nave_lose3);
    UnloadTexture(t->nave_off);
    UnloadTexture(t->nave_escudo);
    UnloadTexture(t->nave_escudo_disparo);

    //Liberamos texturas del alien verde
    UnloadTexture(t->verde_1);
    UnloadTexture(t->verde_2);
    //Liberamos texturas del alien azul
    nloadTexture(t->azul_1);
    UnloadTexture(t->azul_2);
    UnloadTexture(t->azul_bolita);
    //Liberamos texturas del alien amarillo
    UnloadTexture(t->amarillo_1);
    UnloadTexture(t->amarillo_2);
    UnloadTexture(t->amarillo_bala);
    //Liberamos texturas del fondo
    UnloadTexture(t->fondo_azul);
    UnloadTexture(t->fondo_rojo);
    //Liberamos texturas del jefe

}

void start_game(){
	while(!WindowShouldClose());
}

void dimensiones(Texturas *t, Nave *player, Verde *verde, Azul *azul,
	Amarillo *amarillo, Jefe *jefe){
	//OJO: El Texture2D maneja width y height, no ancho y alto
	float escalaNave = 0.10f;
	float escalaAlien = 0.08;
	float escalaJefe = 0.30;

	//Dimensiones de la nave principal
	player->ancho = t->nave.width * escalaNave;
    player->alto  = t->nave.height * escalaNave;

	//Dimensiones del alien azul
	azul->ancho = t->alien_azul.width * escalaAlien;
    azul->alto  = t->alien_azul.height * escalaAlien;
	
	//Dimensiones del alien amarillo
	amarillo->ancho = t->alien_amarillo.width * escalaAlien;
    amarillo->alto  = t->alien_amarillo.height * escalaAlien;
	
	//Dimensiones del alien verde
	verde->ancho = t->alien_verde.ancho * escalaAlien;
	verde->alto = t->alien_verde.alto * escalaAlien;

	//Dimensiones del jefe 
	jefe->ancho = t->jefe.width * escalaJefe;
    jefe->alto  = t->jefe.height * escalaJefe;
}

AudioJuego cargar_audio(){
	//Arreglo de audios 
	AudioJuego a = {0};
	//Musica de fondo
	a.musica_fondo = LoadMusicStream("Musica y Efectos/Musica-fondo.mp3");
    a.musica_combate = LoadMusicStream("Musica y Efectos/Musica-combate.mp3");
    a.musica_jefe = LoadMusicStream("Musica y Efectos/Musica-jefe.mp3");

    //Efectos de sonido
    a.impacto_disparo = LoadSound("Musica y Efectos/Impacto-disparo.mp3");
    a.jefe_eliminacion = LoadSound("Musica y Efectos/Jefe-eliminacion.mp3");
    a.nave_disparo = LoadSound("Musica y Efectos/Nave-disparo.mp3");
    a.risa_jefe = LoadSound("Musica y Efectos/Risa-Jefe.mp3");
    return a;
}

void descargar_audio(AudioJuego *a){
	//Si la lista de audios esta vacia retornamos
	if (a == NULL) return;
	//Vaciamos musica de fondo
    UnloadMusicStream(a->musica_fondo);
    UnloadMusicStream(a->musica_combate);
    UnloadMusicStream(a->musica_jefe);
    //Vaciamos efectos de sonido
    UnloadSound(a->impacto_disparo);
    UnloadSound(a->jefe_eliminacion);
    UnloadSound(a->nave_disparo);
    UnloadSound(a->risa_jefe);
}

//Mueve la nave en el eje x en todos los movimiento
//frame_time: Tiempo transcurrido desde el ultimo cuadro, sirve para que
//el movimiento de la nave no se vea alterado por el rendimiento de la PC
//y así se mueva correpondiente a los FPS asignados
void mover_nave(Nave *player, float frame_time) {
    player->dx = 0.0f;//Reiniciamos el desplazamiento por cada frame
//Si no se reinicia, con pulsar una vez una flecha la nave se desliza

    //Verificamos que flecha esta siendo presionada y movemos la nave
    if (IsKeyDown(KEY_LEFT))  player->dx = -1.0f;
    if (IsKeyDown(KEY_RIGHT)) player->dx =  1.0f;
//Con IsKeyDown logramos que la nave se mueva siempre que la tecla este presionada
//Con IsKeyPressed se tendría que presionar muchas veces para moverla

    player->x += player->dx * player->movimiento * frame_time;

    if (player->x < 0.0f) player->x = 0.0f;
    if (player->x + player->ancho > W_ANCHO) {
        player->x = W_ANCHO - player->ancho;
    }
}
