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

//ESTADOS TEMPORIZADORES DE LA NAVE PARA SU ANIMACION
//Escudo
bool escudo = false;

//Animacion de la nave
float t_animar_nave; //Tiempo de animacion de la nave 
bool N2 = false; //Para intercalar entre N_1 y N_2

//Al momento de perder
int sprite_lose = 0; //Sprite de Game Over de la Nave
float t_lose = 0.0f;
bool lose_end = false; 

//BALAS GENERALES
bool disparo = false;
float static cadencia_nave = 0.5f;
#define BALAS 120;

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
	bool nave; //Si es verdad es de la nave, si es falso, es del alien amrillo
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
void liberar_audio(AudioJuego *a);

//FUNCIONES PRINCIPALES DEL JUEGO
void start_game();
//Movimiento de la nave y los enemigos
void mover_nave(Nave *player, float dt);
void mover_alien_verde(Verde *alien);
void mover_alien_azul(Azul *alien);
void mover_alien_amarillo(Amarillo *alien);
//Animaciones de la nave y los enemigos 
Texture2D animar_nave(Texturas *t,Nave *player, float dt);
Texture2D animar_verde();
Texture2D animar_azul();
Texture2D animar_amarillo();
//Hibotx de la nave y los enemigos
Rectangle hitbox_nave();
Rectangle hitbox_verde();
Rectangle hitbox_azul();
Rectangle hitbox_amarillo();
//Balas 
void crear_bala(Bala balas[], float x, float y, float dy, float vel,
                float ancho, float alto);
void mover_balas(Bala balas[], float dt);
void disparo_doble(Nave *p, Bala balas[],Texturas *t, //Disparo de la nave
                   AudioJuego *audio, float dt);
void dibujar_balas(Bala balas[],Texturas *t); 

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

void liberar_audio(AudioJuego *a){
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
//dt: Tiempo transcurrido desde el ultimo frame, sirve para que
//el movimiento de la nave no se vea alterado por el rendimiento de la PC
//y así se mueva correpondiente a los FPS asignados
void mover_nave(Nave *player, float dt) {
	//Si la vida de la nave llega a cero o no se ha creado la nave
	if (player == NULL || player->vida <= 0) {
        if (player != NULL) player->dx = 0.0f; //Si no 
        return;
    }
    player->dx = 0.0f;//Reiniciamos el desplazamiento por cada frame
//Si no se reinicia, con pulsar una vez una flecha la nave se desliza

    //Verificamos que flecha esta siendo presionada y movemos la nave
    if (IsKeyDown(KEY_LEFT))  player->dx = -1.0f;
    if (IsKeyDown(KEY_RIGHT)) player->dx =  1.0f;
//Con IsKeyDown logramos que la nave se mueva siempre que la tecla este presionada
//Con IsKeyPressed se tendría que presionar muchas veces para moverla

//Formula para mover la nave
    player->x += player->dx * player->movimiento * dt;

    //Establecemos limites para que no se salga del 
    if (player->x < 0.0f) player->x = 0.0f; //Limite inferior
    if (player->x + player->ancho > W_ANCHO) {//Limite superior
        player->x = W_ANCHO - player->ancho; 
//Ajustamos para que el extremo del frame no se salga
    }
}
Texture2D animar_nave(Texturas *t,Nave *player, float dt){
	//SI LA VIDA DE LA NAVE LLEGO A CERO
	if (player->vida <= 0) {
        float intervalo_lose = 1.0f / 3.0f; //Intervalo cada tercio de segundo
        timer_lose += dt;//En cada frame, sumamos lo que duro el frame anterior

//Ciclo que se ejecuta cada vez que el cronometro haya superado el tiempo de 
//intervalo, es decir, cada vez que se  
        while (t_lose >= intervalo_lose && !lose_end) {
            t_lose -= intervalo_lose; 
//Restamos el intervalo del cronometro (1/3) en vez de cambiarlo a 0
//De esta forma si el cronometro se atrada 0.0004 segundos los conserva para
//El siguiente cambio

            //Si no estamos en el ultimo sprite avanzamos al siguiente  
            if (sprite_lose < 2) {
                sprite_lose++;
            } else { 
                sprite_lose = 0;
            }
        }
        //Enviamos el sprite correspondiente
        if(sprite_lose == 0) return t->nave->nave_lose1;
        if(sprite_lose == 1) return t->nave->nave_lose2;
        return t->nave_lose3; //Si no es la 1 y la 2 entonces mandamos la 3

    }
    //SI LA NAVE AUN TIENE VIDA
    float intervalo_nave = 1.0f; 
    t_animar_nave += dt; //En cada frame, sumamos lo que duro el frame anterior

//Verificamos si el cronometro ya superó el tiempo de intervalo
    if(t_animar_nave >= intervalo_nave){  
    	t_animar_nave -= intervalo_nave; //Restamos el intervalo de 1/3 de segundo
    	N2 != N2; //Intercambiamos el sprite que se este usando de la nave base
    }

    //Si esta el escudo activo retornamos el Sprite del Escudo Normal o 
    //El escudo con disparo
    if (escudo) {
        return disparo ? t->nave_escudo_disparo : t->nave_escudo;
    }
    //Si solo el disparo esta activo retornamos la nave con disparo sin escudo
    if (disparo) {
        return t->nave_disparo;
    }
    //Si ni el escudo, ni el disparo esta activo retornamos el sprite opuesto
    //Que tenía la nave base (N_1 o N_2) 
    return N2 ? t->nave_2 : t->nave_1;
}

/*
	Para entender bien como designar si una bala es de la nave o del alien hay
	que tener en cuenta donde esta el origen, el origen (0,0) se genera en la
	esquina superior izquierda, y la nave se pone hasta abajo en la ventana
	es decir, incrementa su valor en Y hasta el borde
	Debido a eso, el desplazamiento de dy de su bala debe ser negativo (dy<0.0f)
	Mientras que el alien amarillo se pone cerca del origen de y, y lo que tiene 
	que hacer es llegar hasta la nave, la cual esta en valores y positivo
	por eso, necesitamos que dy sea positivo (dy>0.0f)
*/
void crear_bala(Bala balas[], float x, float y, float dy, float vel,
                float ancho, float alto){
	//Recorrido del arreglo de balas
	for(int i=0; i < BALAS; i++){
		//Si no hay alguna bala activa
		if(!balas[i].activo){
			balas[i].activo = true; //Habilitamos la lista de balas
			//Coordenadas de la bala
			balas[i].x = x; 
			balas[i].y = y;
			//Desplazamiento en el eje y
			balas[i].dy = dy;
			balas[i].velocidad = vel;
			//Dimensiones
			balas[i].ancho = ancho;
			balas[i].alto = alto;
//Si el desplazamiento es descendente es de la nave, si no, es del alien  
			if(dy<0.0f) balas[i].nave = true;
			else balas[i].nave = false;
			return;
		}
	}
}

void mover_balas(Bala balas[], float dt){
	for(int i = 0;i < BALAS;i++){
		if(!balas[i].activo) continue; //Si la bala no esta activa, la pasamos

//Formula para que movimiento de la nave no se vea alterado por el rendimiento de la PC
		balas[i].y += balas[i].dy * balas[i].velocidad * dt;
		
		//Desactivamos la bala si se sale de los limites
	if(balas[i].y + balas[i].alto < 0.0f || balas[i].y + balas[i].alto > W_ALTO) 
		balas[i].activo = false;
	}
}

void disparo_doble(const Nave *p, Bala balas[], const Texturas *t,
                        const AudioJuego *audio, float dt){
	static float cadencia = 0.0f; 
//Acumula el tiempo (dt) desde el ultimo disparo para respetar el intervalo de 0.5f
    static float t_flash = 0.0f; //Controla el tiempo del sprite de disparo

//Cronometro, si el tiempo del flash llega a 0 o baja de 0 se desactiva el disparo 
    if (t_flash > 0.0f && (t_flash -= dt) <= 0.0f) disparo = false;
    if (p->vida <= 0) return; //Si el jugador perdio impedimos que dispare

    cadencia += dt; //Registramos el tiempo desde el ultimo frame
    //Si se presiono la Q y ya paso el medio segundo para disparar de nuevo 
    if (IsKeyDown(KEY_Q) && cadencia >= 0.5f) {
        cadencia = 0.0f; //Reiniciamos el temporizador para que vuelva a contar
        //Definimos las dimensiones de la bala
        float w = t->nave_bala.width * 0.12f;
        float h = t->nave_bala.height * 0.12f;
//Definimos la coordenada en la que se encuentra la bala, un poco por encima 
//del sprite N_disparo
        float y = p->y + p->alto * 0.25f - h;

        // Creamos las dos balas azules centradas en el destello de las alas
        crear_bala(balas, p->x + p->ancho * 0.12f - w * 0.5f, y, -1.0f, 600.0f, w, h);
        crear_bala(balas, p->x + p->ancho * 0.88f - w * 0.5f, y, -1.0f, 600.0f, w, h);

        disparo = true; //Activamos el disparo para la aniamcion de la nave
        t_flash = 0.10f; //Arrancamos el tiempo del sprite de N_disparo
        PlaySound(audio->nave_disparo); //Emitimos el sonido del disparo
    }
}

void dibujar_balas(Bala balas[],Texturas *t){
	//Ciclo para dinujar todas las balas existentes
	for (int i = 0; i < BALAS; i++) {
        if (!balas[i].activo) continue; //Si la bala no esta activa continuamos

//Cargamos la textura correspondiente, viendo si la bala es de la nave o no
        Texture2D textura = balas[i].nave ? t->nave_bala : t->amarillo_bala;

        Rectangle src = { 0.0f, 0.0f, (float)textura.width, (float)textura.height };
        Rectangle dst = { balas[i].x, balas[i].y, balas[i].ancho, balas[i].alto };

        DrawTexturePro(tex, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }
}
