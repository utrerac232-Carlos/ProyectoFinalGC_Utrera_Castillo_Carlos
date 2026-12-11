/*
OJO: En esta actializacion se uso el apoyo de IA para poder unir el proyecto del rostro con el videojuego
Cosas como: Coordenadas, funcion que abre la boca del rostro, la union del struct jefe con el rostro
Fueron apoyadas con la inteligencia artificial para que quedara todo bien
Tambien se uso como apoyo la IA para las 3 cinematicas
De ahí en fuera del rostro toda la logica del juego es mia
Y 
MUY IMPORTANTE
Los creditos de los sprites se los dejo a Mayra Valeria Montero Durán
Gracias a ella el proyecto tiene sprites de buena calidad y animaciones
*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<raylib.h> 
#include<rlgl.h>
#include<math.h>
#include<stdbool.h> //Para mas tecnicismo con las variables booleanas 
#include<time.h> //Libreria para poder medir el tiempo y variables aleatorias

//raygui: Para la interfaz grafica (vidas, vida jefe y escudo)
//DATOS DE LA VENTANA
#define W_ANCHO 1600 
#define W_ALTO 800 

//ARREGLOS PARA LOS ALIENS
#define MAX_VERDES 100
#define MAX_AMARILLOS 80
#define MAX_ASTEROIDES_CINEMATICA 6
#define MAX_BOLAS_JEFE 60

#define ROSTRO_T 30
#define ROSTRO_MAX 130
#define ROSTRO_PI 3.14159265f
#define ROSTRO_SEG_HALO 200
#define ROSTRO_HALO_SEG 64
#define ROSTRO_HALO_NIVELES 6
#define ROSTRO_Z_RESPLANDOR -0.20f
#define ROSTRO_RISA_FRAME_S 0.130f
#define ROSTRO_RISA_SILENCIO_S 0.340f
#define ROSTRO_RISA_ABIERTA_MAX 0.12f
#define ROSTRO_RISA_ABIERTA_MIN 0.05f
#define ROSTRO_ALTO_REF 1.30f
#define ROSTRO_ANCHO_REF 0.92f
#define alien_vida 100

//ESTADOS TEMPORIZADORES DE LA NAVE PARA SU ANIMACION
//Escudo
bool escudo = false;
#define DURACION 3.0f //Tiempo que durará el escudo activo
#define ENFRIAMIENTO 15.0f 	//Tiempo de recarga
#define RADIO 42.0f	//Radio que abarcara el escudo

//Animacion de la nave
float t_animar_nave; //Tiempo de animacion de la nave 
bool N2 = false; //Para intercalar entre N_1 y N_2

//Al momento de perder
int sprite_lose = 0; //Sprite de Game Over de la Nave
float t_lose = 0.0f;
bool lose_end = false; 

//BALAS GENERALES
bool disparo = false;
static float cadencia_nave = 0.5f;
#define BALAS 120

bool omitir_cinematica_1 = false;
bool omitir_cinematica = false;
bool saltar_cinematica_1 = false;
//Bandera para mostrar u ocultar el mallado del jefe segun la etapa
static bool mostrar_mallado_jefe = true;

typedef enum {
    ROSTRO_NEUTRO = 1,
    ROSTRO_FELIZ = 2,
    ROSTRO_TRISTE = 3,
    ROSTRO_ENOJADO = 4,
    ROSTRO_BOCA_ABIERTA = 5
} ExpresionRostro;

typedef struct arista{
    int dest;
    struct arista *next;
}Arista;

typedef struct nodo{
    char region[ROSTRO_T];
    float xBase, yBase;
    float xNew, yNew;
    float u, v;
    Arista *list_aris;
}Nodo;

typedef struct grafo{
    Nodo *Nodos;
    int numNodos;
    int capacidad;
}Grafo;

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
	bool activo;
	//Coordenadas de posicion
	float x;
	float y;
	//Movimiento del alien y RG izquierdo o derecho
	float dx;
	float dy;
	int dir_x; //Para saber si sale de la izquierda o derecha (-1 o 1)
	float velocidad;
	//Tamaño del modelo
	float ancho;
	float alto;
}Verde;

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
	int dir_x; // -1 izquierda 1 derecha 
	//Mecanicas del disparo
	int disparo; //Daño del disparo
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
	//Conexion con el grafo
	Grafo *rostro;
	//Expresiones
	int expresion;
	int expresion_previa;
	float apertura_boca;
	bool riendo;
	//Tiempos
	int frame_risa;
	float t_risa;
	float t_risa_inicio;
	//Fase y atributos para la pelea
	int fase;
	float t_disparo;
	float intervalo_disparo;
	float vel_bola;
	int dano_bola;
}Jefe;

//DATOS DE LOS ASTEROIDES
typedef struct asteroide {
    int vida;
    bool activo;
    int tamano; // 0 = grande, 1 = mediano, 2 = pequeno 
    // Coordenadas de posicion
    float x;
    float y;
    // Coordenadas de desplazamiento
    float dx;
    float dy;
    // Tamano del modelo
    float ancho;
    float alto;
} Asteroide;

//DATOS DEL AGUJERO NEGRO
typedef struct agujero_negro {
    bool activo;
    // Coordenadas de posicion
    float x;
    float y;
    // Tamano del modelo
    float ancho;
    float alto;
} AgujeroNegro;

typedef struct bola_jefe {
    bool activo;
    bool base;
    int dano;
    // Coordenadas de posicion
    float x;
    float y;
    // Coordenadas de desplazamiento
    float dx;
    float dy;
    float velocidad;
    // Tamano del modelo
    float ancho;
    float alto;
} BolaJefe;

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

	//Sprites del alien amarillo
	Texture2D amarillo_1;
    Texture2D amarillo_2;
    Texture2D amarillo_bala;
	
	// Sprites del jefe (por ahora bola azul y roja)
	Texture2D jefe_bola_azul;
	Texture2D jefe_bola_roja;

	// Asteroide
	Texture2D asteroide_grande;
	
	//Agujero negro
	Texture2D agujero_negro;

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

//Nodos pa lista
typedef struct estadistica{
	char alien[40];
	int eliminaciones;
	struct estadistica *next;
}Estadistica;

//Nodos pa pila 
typedef struct historial{
	char alien[40];
	struct historial *next;
}Historial;

//Estados generales para la funcion principal start_game()
typedef enum {
    MENU,
    CINEMATICA_1,
    PELEA_ALIENS,
    CINEMATICA_2,
    PELEA_JEFE,
    CINEMATICA_3,
    GAME_OVER,
    SALIR
} EstadoJuego;

static Grafo *gh = NULL;
static int *tri_rostro = NULL;
static int num_tri_rostro = 0;
static int *tri_halo = NULL;
static int num_tri_halo = 0;

// --- PROTOTIPOS: ANIMACION ---
Texture2D animar_nave(Texturas *t, Nave *player, float dt);
Texture2D animar_verde(Texturas *t, float dt);
Texture2D animar_amarillo(Texturas *t, float dt);
void resetBaseRostro(Jefe *j);
void usarCenoRostro(Jefe *j, int intenso);
void abrirBocaRostro(Jefe *j, float apertura);
void abrirBocaCircularRostro(Jefe *j, float apertura);
void usarExpresionRostro(Jefe *j, ExpresionRostro n);
void aplicarFrameRisaJefe(Jefe *j, int frame);
void iniciarRisaJefe(Jefe *j, Audio *a);
void detenerRisaJefe(Jefe *j, Audio *a, int restaurar);
void actualizarRisaJefe(Jefe *j, Audio *a, float dt);
void actualizarFaseJefe(Jefe *j);

// --- PROTOTIPOS: MOVIMIENTO ---
void mover_nave(Nave *player, float dt);
void mover_verde(Verde *alien, Nave *player, int dano_nave, float dt);
void mover_amarillo(Amarillo *alien, Bala balas[], Texturas *t, float dt);
void mover_jefe(Jefe *j, float dt);
void mover_bolas_jefe(BolaJefe bolas[], int max_bolas, float dt);
void crear_bala(Bala balas[], float x, float y, float dy, float vel,
                float ancho, float alto);
void mover_balas(Bala balas[], float dt);
void disparo_doble(Nave *p, Bala balas[], Texturas *t, //Disparo de la nave
                   Audio *audio, float dt);
void usar_escudo(Nave *player, float dt);

// --- PROTOTIPOS: HITBOX ---
Rectangle hitbox_nave(Nave *player);
Rectangle hitbox_verde(Verde *alien);
Rectangle hitbox_amarillo(Amarillo *alien);
Rectangle hitbox_asteroide(Asteroide *asteroide);
Rectangle hitbox_bola_jefe(float x, float y, float ancho, float alto);
Rectangle hitbox_jefe(Jefe *j);
void colisiones(Nave *player, Verde verdes[], Amarillo amarillos[],
                Bala balas[], BolaJefe bolas_jefe[], Asteroide asteroides[],
                int max_asteroides, Jefe *jefe, Audio *audio,
                Estadistica *stats, Historial **registro);

// --- PROTOTIPOS: SPAWN Y GENERADOR ---
void spawn_verde(Verde *alien, int dir_x, float vel, float paso_y);
void spawn_amarillo(Amarillo *alien, int dir_x, float vel, float vel_bala,
                    float intervalo, int dano_disparo);
void spawn_bola_jefe(BolaJefe bolas[], int max_bolas, Jefe *jefe, Texturas *t,
                     bool base, float vel, int dano, float escala);
void spawn_asteroide(Asteroide *ast, Texturas *t, float x, float y,
                     float dx, float dy, int vida, float escala);
void spawn_agujero_negro(AgujeroNegro *ag, Texturas *t, float x, float y, float escala);
void generador(Verde verdes[], Amarillo amarillos[], float ancho_verde,
               float alto_verde, float ancho_amarillo, float alto_amarillo,
               float dt, bool permitir_spawn);
void spawn_jefe(Jefe *j, Nave *player);

// --- PROTOTIPOS: DIBUJO ---
void dibujar_balas(Bala balas[], Texturas *t);
void dibujar_bolas_jefe(BolaJefe bolas[], int max_bolas, Texturas *t);
void dibujar_agujero_negro(AgujeroNegro *agujero, Texturas *t);
void dibujarHaloFisicoRostro(Jefe *j);
void haloRostro(Jefe *j);
void brilloRegionRostro(Jefe *j, int *idx, int n, unsigned char r, unsigned char g, unsigned char b, float grosor);
void dibujarRegionRostro(Jefe *j, int *id, int n, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
void ojosYlabiosRostro(Jefe *j);
void dibujarMalladoRostro(Jefe *j);
void dibujarMascaraRostro(Jefe *j);
void dibujar_jefe(Jefe *j, Nave *player);

// --- PROTOTIPOS: PANTALLAS ---
int menu(Nave *player, Texturas *t, Audio *a);
void show_estadisticas(Estadistica *stat, Audio *a);
void show_historial(Historial *tope, Audio *a);
int pausa(Audio *a, Estadistica *stats, Historial *registro);
int game_over(Audio *a, Estadistica *stats, Historial *registro);

// --- PROTOTIPOS: FLUJO ---
void cinematica_1(Nave *player, AgujeroNegro *agujero, Texturas *t, Audio *a);
void cinematica_2(Nave *player, Jefe *jefe, Texturas *t, Audio *a);
void cinematica_3(Nave *player, Jefe *jefe, Texturas *t, Audio *a);
int pelea_aliens(Nave *player, Texturas *t, Audio *a,
                  Estadistica *stats, Historial **registro);
void pelea_jefe(Nave *player, Jefe *jefe, Texturas *t, Audio *a,
                Estadistica *stats, Historial **registro);
void start_game(Nave *player, Jefe *jefe, Texturas *t, Audio *a);

// --- PROTOTIPOS: RECURSOS, GRAFO Y ESTRUCTURAS ---
Texturas cargar_texturas();
void liberar_texturas(Texturas *t);
void dimensiones(Texturas *t, Nave *player, Verde *verde,
               Amarillo *amarillo, Jefe *jefe,
               Asteroide *asteroide, AgujeroNegro *agujero);
Audio cargar_audio();
void liberar_audio(Audio *a);
Grafo *crearGrafo(int capacidad);
int agregarNodo(Grafo *g, const char *region, float x, float y);
void agregarArista(Grafo *g, int origen, int destino);
int conexion(Grafo *g, int origen, int destino);
void triangulosRostro(Grafo *g);
void Rostro(Grafo *g);
void triangulosHaloRostro(Grafo *halo_g);
void construirHaloFisicoRostro();
void freeGrafoRostro(Grafo *fg);
void inicializar_rostro_jefe(Jefe *j);
void liberar_rostro_jefe(Jefe *j);
Estadistica *crear_estadisticas();
void sumar_estadistica(Estadistica *head, char *tipo);
void free_estadistica(Estadistica **head);
Historial *crear_historial();
void push_historial(Historial **tope, char *nombre);
void pop_historial(Historial **tope, char *destino, int tamano);
void free_historial(Historial **tope);
void registrar_eliminacion(Estadistica *stat, Historial **registro, char *tipo_alien);

int main(int argc, char const *argv[]){
	srand(time(NULL)); // Semilla aleatoria
	
	InitWindow(W_ANCHO,W_ALTO, "Proyecto Dead Space");
	InitAudioDevice(); //Inicializamos el dispositivo de audio
	SetTargetFPS(60); //Establecemos a que FPS ira el juego

//Cargamos texturas y audio despues de Init Window y antes de empezar el juego
	Texturas t = cargar_texturas();
	Audio a = cargar_audio();
//Cargamos la lista de aliens, jefe, nave, asteroides y agujero negro
	Nave player = {0};
	Amarillo amarillo = {0};
	Verde verde = {0};
	Jefe jefe = {0};
	Asteroide asteroide = {0};
	AgujeroNegro agujero = {0};

	inicializar_rostro_jefe(&jefe);

	//Calculamos las dimensiones
	dimensiones(&t, &player, &verde, &amarillo, &jefe, &asteroide, &agujero);
	 
	//Ejecutamos el flujo completo del juego contenido en start_game
	start_game(&player, &jefe, &t, &a);
	//Terminamos todo antes de cerrar 
	liberar_rostro_jefe(&jefe);
	liberar_audio(&a); //Liberamos audio
	liberar_texturas(&t); //Liberamos texturas
	CloseAudioDevice(); //Finalizamos el dispositivo de audio
	CloseWindow(); //Cerammos la ventana

	return 0;
}

//Lee imagenes desde el disco, crea texturas y memoria en la VRAM y devuelve 
//un Texture2D 
Texturas cargar_texturas(){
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
    
    //Texturas del alien amarillo
    t.amarillo_1 = LoadTexture("Alien_Amarillo/Y_1.png");
    t.amarillo_2 = LoadTexture("Alien_Amarillo/Y_2.png");
    t.amarillo_bala = LoadTexture("Alien_Amarillo/Y_bala.png");

	//Texturas del jefe del jefe 
	t.jefe_bola_azul = LoadTexture("Jefe/Bola_azul.png");
	t.jefe_bola_roja = LoadTexture("Jefe/Bola_roja.png");

	//Texturas del Asteroide
	t.asteroide_grande  = LoadTexture("Asteroides y agujero/A_grande.png");
	//Textura del agujero negro
	t.agujero_negro = LoadTexture("Asteroides y agujero/N.png");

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
    //Liberamos texturas del alien amarillo
    UnloadTexture(t->amarillo_1);
    UnloadTexture(t->amarillo_2);
    UnloadTexture(t->amarillo_bala);
	//Liberamos texturas del jefe
	UnloadTexture(t->jefe_bola_azul);
	UnloadTexture(t->jefe_bola_roja);

	//Liberamos textura del asteroide
	UnloadTexture(t->asteroide_grande);

	//Liberamos texturas del agujero negro
	UnloadTexture(t->agujero_negro);


    //Liberamos texturas del fondo
    UnloadTexture(t->fondo_azul);
    UnloadTexture(t->fondo_rojo);

}

//Calcula las dimensiones iniciales de la nave, enemigos, jefe y objetos de cinematica
void dimensiones(Texturas *t, Nave *player, Verde *verde,
               Amarillo *amarillo, Jefe *jefe,
               Asteroide *asteroide, AgujeroNegro *agujero) {
    //OJO: El Texture2D maneja width y height, no ancho y alto
    float escalaNave    = 0.10f;
    float escalaAlien   = 0.08f;
    float escalaAst     = 0.12f;
    float escalaAgujero = 0.25f;

    //Dimensiones de la nave principal
    player->ancho = t->nave_1.width * escalaNave;
    player->alto  = t->nave_1.height * escalaNave;

    //Dimensiones del alien amarillo
    if (amarillo != NULL) {
        amarillo->ancho = t->amarillo_1.width * escalaAlien;
        amarillo->alto  = t->amarillo_1.height * escalaAlien;
    }

    //Dimensiones del alien verde
    if (verde != NULL) {
        verde->ancho = t->verde_1.width * escalaAlien;
        verde->alto  = t->verde_1.height * escalaAlien;
    }

    //Dimensiones del jefe reducidas a la mitad de su ancho proporcional
    if (jefe != NULL) {
        jefe->alto  = player->alto * 1.0f;
        jefe->ancho = jefe->alto * (ROSTRO_ANCHO_REF / ROSTRO_ALTO_REF)/2;
    }

//En las siguientes texturas ponemos la condicional porque solo se usaran
//En la animación 1
    //Dimensiones del asteroide 
    if (asteroide != NULL) {
    	asteroide->ancho = t->asteroide_grande.width * escalaAst;
    	asteroide->alto  = t->asteroide_grande.height * escalaAst;
	}

    //Dimensiones del agujero negro 
    if (agujero != NULL) {
        agujero->ancho = t->agujero_negro.width * escalaAgujero;
        agujero->alto  = t->agujero_negro.height * escalaAgujero;
    }
}

//Carga las pistas musicales y efectos de sonido del juego
Audio cargar_audio(){
	//Arreglo de audios 
	Audio a = {0};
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

void liberar_audio(Audio *a){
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

Grafo *crearGrafo(int capacidad){
    Grafo *newNode = (Grafo*)malloc(sizeof(Grafo)); //Memoria del grafo
    newNode->Nodos = (Nodo*)malloc(sizeof(Nodo) * capacidad);
//Memoria de los nodos segun su capacidad
    newNode->numNodos = 0; //Declaramos numero de nodos por el momento
    newNode->capacidad = capacidad; //Declaramos la capacidad del Grafo
    return newNode;
}

int agregarNodo(Grafo *g, const char *region, float x, float y){//Coordenadas y region del punto

    //Si el numero de nodos supera la capacidad la duplicamos
    if (g->numNodos >= g->capacidad){
        g->capacidad *= 2;
        g->Nodos = (Nodo*)realloc(g->Nodos, sizeof(Nodo)*g->capacidad);
    }

    int idx = g->numNodos; //Para ahorrarnos la fatiga ponemos el numero de Nodos en idx g->Nodos[0]
    strncpy(g->Nodos[idx].region, region, ROSTRO_T - 1); //Pasamos el nombre de la region que ocupa el Nodo
    g->Nodos[idx].region[ROSTRO_T - 1] = '\0';
    //Pasamos coordenadas del punto (Tienen rango de -1 a 1)
    g->Nodos[idx].xBase = x;
    g->Nodos[idx].yBase = y;
    //Ponemos las coordenadas nuevas iguales a la base (por ahora) 
    g->Nodos[idx].xNew  = x;
    g->Nodos[idx].yNew  = y;

    //Coordenadas de textura (Deben tener un rango de 0 a 1, sin numeros negativos)
    g->Nodos[idx].u=(x + 1.0f) / 2.0f; //ejemplo: -0.2+1= 0.8/2= 0.4
    g->Nodos[idx].v=(y + 1.0f) / 2.0f; //ejemplo: 1+1= 2/2= 1.0

//Ponemos lista de aristas del Nodo en NULL 
    g->Nodos[idx].list_aris = NULL;

    g->numNodos++;
    return idx; //Regresamos el indice, util para conectar despues
}

void agregarArista(Grafo *g, int origen, int destino){
    //Creacion de Arista y conexion Origen->destino
    Arista *newAris = (Arista *)malloc(sizeof(Arista));
    newAris->dest = destino; //Asignación del nodo Detsino
    newAris->next = g->Nodos[origen].list_aris; //La arista apunta a la antigua cabeza de la lista
    g->Nodos[origen].list_aris = newAris; //Ponemos a la nueva arista en la cabeza

    // Agregamos arista inversa para que sea bidireccional
    Arista *inversa = (Arista *)malloc(sizeof(Arista));
    inversa->dest = origen;
    inversa->next = g->Nodos[destino].list_aris;
    g->Nodos[destino].list_aris = inversa;
}

int conexion(Grafo *g, int origen, int destino){
    Arista *current = g->Nodos[origen].list_aris; 
//Puntero que apunta a la lista de arista del nodo origen
    //Recorremos todos los vecimos del nodo y vemos si coincide con la variable destino
    while(current!=NULL){
//Si el nodo coincide con el destino, si hay conexion y retorna verdadero, si no, sigue
//Con la siguiente arista
        if(current->dest==destino) return 1; 
        current=current->next;
    }
    return 0;

}

void triangulosRostro(Grafo *g){
    int capacidad = 1024; //Definimos la capacidad inicial de triangulos posibles
    free(tri_rostro); //Liberamos memoria por si fue llamada otra vez
    tri_rostro = (int *)malloc(sizeof(int) * 3 * capacidad);
    //Declaramos la memoria del arreglo (reserva 3 enteros por triangulo)
    num_tri_rostro = 0; //Receteamos el numero de triangulos existentes

    //Busqueda exaustiva para los triangulos 

    //Verifica con j=i+1 y dl k=j+1 para obligar la condición i<j<k para que el di
    for(int i=0; i<g->numNodos; i++){
//Recorre todos los nodos del grafo, evaluando el primer vertice (un triangulo tiene 3 vertices)
        for(int j=i+1; j<g->numNodos; j++){//Hace lo mismo para evaluar el segundo vertice
            if(!conexion(g,i,j)) continue; //Si no hay una conexion, continuamos con lo siguiente
//Revisamos la conexion del unico lado que no depende de k(i,j)
//Lados disponibles en un triangulo i,j,k: (i,j),(i,k) y (j,k)
//Si lo agregamos con los AND al (i,j) no tener conexion no imprimiría el resto
                for(int k=j+1; k<g->numNodos; k++){//Hace lo mismo para evaluar el tercer vertice
                    if(conexion(g,i,k) && conexion(g,j,k)){
                        //Verificamos si tenemos la capacidad suficiente para los triangulos
                        if(num_tri_rostro >= capacidad){
                        capacidad *= 2;
                        tri_rostro = (int *)realloc(tri_rostro, sizeof(int) * 3 * capacidad);
                    }
                    //De esta forma de almacenamiento guardamos vectores [0,1,2...] sin necesidad
                    //De usar una variable del ciclo y de una forma más dinamica 
                    tri_rostro[3*num_tri_rostro + 0] = i;
                    tri_rostro[3*num_tri_rostro + 1] = j;
                    tri_rostro[3*num_tri_rostro + 2] = k;
                    num_tri_rostro++; //Incrementamos el numero de triangulos
                }
            }
        }
    }

}

void Rostro(Grafo *g) {
    //CONTORNO EXTERIOR (0 a 29) ---
    int c0  = agregarNodo(g, "Contorno_Sien_Izq",        -0.4582f,  0.2214f);
    int c1  = agregarNodo(g, "Contorno_Sien_Baja_Izq",   -0.4500f,  0.1100f);
    int c2  = agregarNodo(g, "Contorno_Pomulo_Izq",      -0.4410f,  0.0125f);
    int c3  = agregarNodo(g, "Contorno_Pomulo_Bajo_Izq", -0.4300f, -0.0900f);
    int c4  = agregarNodo(g, "Contorno_Mejilla_Izq",     -0.4185f, -0.1982f);
    int c5  = agregarNodo(g, "Contorno_Mejilla_Baja_Izq",-0.3950f, -0.2900f);
    int c6  = agregarNodo(g, "Contorno_Mandibula_Izq",   -0.3721f, -0.3841f);
    int c7  = agregarNodo(g, "Contorno_Mand_Baja_Izq",   -0.2854f, -0.5210f);
    int c8  = agregarNodo(g, "Contorno_Menton_Izq",      -0.1820f, -0.6125f);
    int c9  = agregarNodo(g, "Contorno_Barbilla_Izq",    -0.0891f, -0.6650f);
    int c10 = agregarNodo(g, "Contorno_Barbilla_Centro",  0.0021f, -0.6812f);
    int c11 = agregarNodo(g, "Contorno_Barbilla_Der",     0.0915f, -0.6645f);
    int c12 = agregarNodo(g, "Contorno_Menton_Der",       0.1845f, -0.6110f);
    int c13 = agregarNodo(g, "Contorno_Mand_Baja_Der",    0.2880f, -0.5195f);
    int c14 = agregarNodo(g, "Contorno_Mandibula_Der",    0.3742f, -0.3820f);
    int c15 = agregarNodo(g, "Contorno_Mejilla_Baja_Der", 0.3970f, -0.2900f);
    int c16 = agregarNodo(g, "Contorno_Mejilla_Der",      0.4205f, -0.1950f);
    int c17 = agregarNodo(g, "Contorno_Pomulo_Bajo_Der",  0.4320f, -0.0900f);
    int c18 = agregarNodo(g, "Contorno_Pomulo_Der",       0.4431f,  0.0150f);
    int c19 = agregarNodo(g, "Contorno_Sien_Baja_Der",    0.4520f,  0.1100f);
    int c20 = agregarNodo(g, "Contorno_Sien_Der",        0.4602f,  0.2235f);

    int c21 = agregarNodo(g, "Cabeza_Temporal_Der",       0.4100f,  0.3400f);
    int c22 = agregarNodo(g, "Cabeza_Sup_Der",            0.3500f,  0.4500f);
    int c23 = agregarNodo(g, "Cabeza_Alta_Der",           0.2600f,  0.5300f);
    int c24 = agregarNodo(g, "Cabeza_Corta_Der",          0.1800f,  0.5800f);
    int c25 = agregarNodo(g, "Cabeza_Cresta_Centro",      0.0000f,  0.6200f);
    int c26 = agregarNodo(g, "Cabeza_Corta_Izq",         -0.1800f,  0.5800f);
    int c27 = agregarNodo(g, "Cabeza_Alta_Izq",          -0.2600f,  0.5300f);
    int c28 = agregarNodo(g, "Cabeza_Sup_Izq",           -0.3500f,  0.4500f);
    int c29 = agregarNodo(g, "Cabeza_Temporal_Izq",      -0.4100f,  0.3400f);

    //FRENTE (30 a 37) ---
    int f30 = agregarNodo(g, "Frente_Alta_Izq",          -0.2500f,  0.4600f);
    int f31 = agregarNodo(g, "Frente_Alta_Centro",        0.0000f,  0.4800f);
    int f32 = agregarNodo(g, "Frente_Alta_Der",           0.2500f,  0.4600f);
    int f33 = agregarNodo(g, "Frente_Mid_Izq",           -0.2800f,  0.3600f);
    int f34 = agregarNodo(g, "Frente_Mid_CentroIzq",     -0.1400f,  0.3700f);
    int f35 = agregarNodo(g, "Frente_Mid_Centro",         0.0000f,  0.3800f);
    int f36 = agregarNodo(g, "Frente_Mid_CentroDer",      0.1400f,  0.3700f);
    int f37 = agregarNodo(g, "Frente_Mid_Der",            0.2800f,  0.3600f);

    //CEJAS Y ENTRECEJO (38 a 49) ---
    int e38 = agregarNodo(g, "Ceja_Izq_Ext",             -0.3300f,  0.2000f);
    int e39 = agregarNodo(g, "Ceja_Izq_MidExt",          -0.2600f,  0.2250f);
    int e40 = agregarNodo(g, "Ceja_Izq_Mid",             -0.1900f,  0.2350f);
    int e41 = agregarNodo(g, "Ceja_Izq_MidInt",          -0.1200f,  0.2200f);
    int e42 = agregarNodo(g, "Ceja_Izq_Int",             -0.0600f,  0.1950f);
    int e43 = agregarNodo(g, "Entrecejo_Centro",          0.0000f,  0.1850f);
    int e44 = agregarNodo(g, "Ceja_Der_Int",              0.0600f,  0.1950f);
    int e45 = agregarNodo(g, "Ceja_Der_MidInt",           0.1200f,  0.2200f);
    int e46 = agregarNodo(g, "Ceja_Der_Mid",              0.1900f,  0.2350f);
    int e47 = agregarNodo(g, "Ceja_Der_MidExt",           0.2600f,  0.2250f);
    int e48 = agregarNodo(g, "Ceja_Der_Ext",              0.3300f,  0.2000f);
    int e49 = agregarNodo(g, "Glabela_Alta",              0.0000f,  0.2600f);

    //OJOS (50 a 71) ---
    int o50 = agregarNodo(g, "Ojo_Izq_EsquinaExt",       -0.3350f,  0.0800f);
    int o51 = agregarNodo(g, "Ojo_Izq_SupExt",           -0.2800f,  0.1150f);
    int o52 = agregarNodo(g, "Ojo_Izq_SupMid",           -0.2200f,  0.1280f);
    int o53 = agregarNodo(g, "Ojo_Izq_SupInt",           -0.1600f,  0.1120f);
    int o54 = agregarNodo(g, "Lagrimal_Izq",             -0.1100f,  0.0800f);
    int o55 = agregarNodo(g, "Ojo_Izq_InfInt",           -0.1600f,  0.0520f);
    int o56 = agregarNodo(g, "Ojo_Izq_InfMid",           -0.2200f,  0.0450f);
    int o57 = agregarNodo(g, "Ojo_Izq_InfExt",           -0.2800f,  0.0580f);
    int o58 = agregarNodo(g, "Pupila_Izq",               -0.2200f,  0.0860f);
    int o59 = agregarNodo(g, "Parpado_Sup_Izq",          -0.2200f,  0.1550f);
    int o60 = agregarNodo(g, "Ojera_Izq",                -0.2200f,  0.0100f);

    int o61 = agregarNodo(g, "Lagrimal_Der",              0.1100f,  0.0800f);
    int o62 = agregarNodo(g, "Ojo_Der_SupInt",            0.1600f,  0.1120f);
    int o63 = agregarNodo(g, "Ojo_Der_SupMid",            0.2200f,  0.1280f);
    int o64 = agregarNodo(g, "Ojo_Der_SupExt",            0.2800f,  0.1150f);
    int o65 = agregarNodo(g, "Ojo_Der_EsquinaExt",        0.3350f,  0.0800f);
    int o66 = agregarNodo(g, "Ojo_Der_InfExt",            0.2800f,  0.0580f);
    int o67 = agregarNodo(g, "Ojo_Der_InfMid",            0.2200f,  0.0450f);
    int o68 = agregarNodo(g, "Ojo_Der_InfInt",            0.1600f,  0.0520f);
    int o69 = agregarNodo(g, "Pupila_Der",                0.2200f,  0.0860f);
    int o70 = agregarNodo(g, "Parpado_Sup_Der",           0.2200f,  0.1550f);
    int o71 = agregarNodo(g, "Ojera_Der",                 0.2200f,  0.0100f);

    //NARIZ (72 a 83) ---
    int n72 = agregarNodo(g, "Tabique_Alto",              0.0000f,  0.1400f);
    int n73 = agregarNodo(g, "Tabique_MidAlto",           0.0000f,  0.0800f);
    int n74 = agregarNodo(g, "Tabique_Medio",             0.0000f,  0.0100f);
    int n75 = agregarNodo(g, "Tabique_Bajo",              0.0000f, -0.0600f);
    int n76 = agregarNodo(g, "Punta_Nariz",               0.0000f, -0.1400f);
    int n77 = agregarNodo(g, "Subnasal",                  0.0000f, -0.2200f);
    int n78 = agregarNodo(g, "Nariz_Lat_Izq",            -0.0550f, -0.0400f);
    int n79 = agregarNodo(g, "Aleta_Izq_Sup",            -0.0800f, -0.1100f);
    int n80 = agregarNodo(g, "Aleta_Izq_Inf",            -0.1150f, -0.1700f);
    int n81 = agregarNodo(g, "Nariz_Lat_Der",             0.0550f, -0.0400f);
    int n82 = agregarNodo(g, "Aleta_Der_Sup",             0.0800f, -0.1100f);
    int n83 = agregarNodo(g, "Aleta_Der_Inf",             0.1150f, -0.1700f);

    //PÓMULOS Y MEJILLAS (84 a 95) ---
    int p84 = agregarNodo(g, "Pomulo_Alto_Izq",          -0.3100f, -0.0200f);
    int p85 = agregarNodo(g, "Pomulo_Mid_Izq",           -0.2300f, -0.0800f);
    int p86 = agregarNodo(g, "Mejilla_Centro_Izq",       -0.2000f, -0.1800f);
    int p87 = agregarNodo(g, "Mejilla_Baja_Izq",         -0.1800f, -0.2800f);
    int p88 = agregarNodo(g, "Surco_Nasolabial_Izq1",    -0.1100f, -0.2500f);
    int p89 = agregarNodo(g, "Surco_Nasolabial_Izq2",    -0.1500f, -0.3300f);

    int p90 = agregarNodo(g, "Pomulo_Alto_Der",           0.3100f, -0.0200f);
    int p91 = agregarNodo(g, "Pomulo_Mid_Der",            0.2300f, -0.0800f);
    int p92 = agregarNodo(g, "Mejilla_Centro_Der",        0.2000f, -0.1800f);
    int p93 = agregarNodo(g, "Mejilla_Baja_Der",          0.1800f, -0.2800f);
    int p94 = agregarNodo(g, "Surco_Nasolabial_Der1",     0.1100f, -0.2500f);
    int p95 = agregarNodo(g, "Surco_Nasolabial_Der2",     0.1500f, -0.3300f);

    //BOCA (96 a 115) ---
    int b96  = agregarNodo(g, "Comisura_Izq",            -0.2000f, -0.3700f);
    int b97  = agregarNodo(g, "LabioSup_Ext_Izq2",       -0.1300f, -0.3400f);
    int b98  = agregarNodo(g, "LabioSup_Ext_Izq1",       -0.0600f, -0.3250f);
    int b99  = agregarNodo(g, "Arco_Cupido_Centro",       0.0000f, -0.3300f);
    int b100 = agregarNodo(g, "LabioSup_Ext_Der1",        0.0600f, -0.3250f);
    int b101 = agregarNodo(g, "LabioSup_Ext_Der2",        0.1300f, -0.3400f);
    int b102 = agregarNodo(g, "Comisura_Der",             0.2000f, -0.3700f);

    int b103 = agregarNodo(g, "LabioInf_Ext_Der2",        0.1300f, -0.4200f);
    int b104 = agregarNodo(g, "LabioInf_Ext_Der1",        0.0600f, -0.4400f);
    int b105 = agregarNodo(g, "LabioInf_Ext_Centro",      0.0000f, -0.4500f);
    int b106 = agregarNodo(g, "LabioInf_Ext_Izq1",       -0.0600f, -0.4400f);
    int b107 = agregarNodo(g, "LabioInf_Ext_Izq2",       -0.1300f, -0.4200f);

    int b108 = agregarNodo(g, "Boca_Int_Izq",            -0.1750f, -0.3700f);
    int b109 = agregarNodo(g, "Boca_Int_SupIzq",         -0.0800f, -0.3550f);
    int b110 = agregarNodo(g, "Boca_Int_SupCentro",       0.0000f, -0.3600f);
    int b111 = agregarNodo(g, "Boca_Int_SupDer",          0.0800f, -0.3550f);
    int b112 = agregarNodo(g, "Boca_Int_Der",             0.1750f, -0.3700f);
    int b113 = agregarNodo(g, "Boca_Int_InfDer",          0.0800f, -0.3850f);
    int b114 = agregarNodo(g, "Boca_Int_InfCentro",       0.0000f, -0.3900f);
    int b115 = agregarNodo(g, "Boca_Int_InfIzq",         -0.0800f, -0.3850f);

    //MENTÓN Y BARBILLA (116 a 123) ---
    int m116 = agregarNodo(g, "Foso_Menton",              0.0000f, -0.5000f);
    int m117 = agregarNodo(g, "Menton_Sup_Izq",          -0.0900f, -0.5200f);
    int m118 = agregarNodo(g, "Menton_Sup_Der",           0.0900f, -0.5200f);
    int m119 = agregarNodo(g, "Menton_Mid_Izq",          -0.1200f, -0.5800f);
    int m120 = agregarNodo(g, "Menton_Mid_Centro",        0.0000f, -0.5900f);
    int m121 = agregarNodo(g, "Menton_Mid_Der",           0.1200f, -0.5800f);
    int m122 = agregarNodo(g, "Barbilla_Int_Izq",        -0.0500f, -0.6200f);
    int m123 = agregarNodo(g, "Barbilla_Int_Der",         0.0500f, -0.6200f);


    //TRIANGULACIÓN DE LA MALLA 

    //Contorno Exterior
    //Este ciclo se encarga de conectar los bordes del rostro como si fuera una U
    for (int i = 0; i < 20; i++) agregarArista(g, i, i + 1);
    agregarArista(g, c20, c21); agregarArista(g, c21, c22); agregarArista(g, c22, c23);
    agregarArista(g, c23, c24); agregarArista(g, c24, c25); agregarArista(g, c25, c26);
    agregarArista(g, c26, c27); agregarArista(g, c27, c28); agregarArista(g, c28, c29);
    agregarArista(g, c29, c0);

    //Frente y Bóveda Superior (Conexiones cruzadas)
    agregarArista(g, c29, f30); agregarArista(g, c28, f30); agregarArista(g, c27, f30);
    agregarArista(g, c26, f31); agregarArista(g, c25, f31); agregarArista(g, c24, f31);
    agregarArista(g, c23, f32); agregarArista(g, c22, f32); agregarArista(g, c21, f32);
    
    agregarArista(g, f30, f31); agregarArista(g, f31, f32);
    agregarArista(g, f30, f33); agregarArista(g, f30, f34); agregarArista(g, f31, f34);
    agregarArista(g, f31, f35); agregarArista(g, f31, f36); agregarArista(g, f32, f36);
    agregarArista(g, f32, f37);
    agregarArista(g, f33, f34); agregarArista(g, f34, f35); agregarArista(g, f35, f36); agregarArista(g, f36, f37);

    // Conexión Frente - Sienes - Cejas
    agregarArista(g, c0, f33);  agregarArista(g, c0, e38);  agregarArista(g, f33, e38);
    agregarArista(g, f33, e39); agregarArista(g, f34, e39); agregarArista(g, f34, e40);
    agregarArista(g, f34, e41); agregarArista(g, f35, e41); agregarArista(g, f35, e42);
    agregarArista(g, f35, e49);
    agregarArista(g, f35, e44); agregarArista(g, f36, e45); agregarArista(g, f36, e46);
    agregarArista(g, f37, e47); agregarArista(g, f37, e48); agregarArista(g, c20, f37);
    agregarArista(g, c20, e48);

    //Cejas y Entrecejo
//Este ciclo conecta las cejas y crea una pequeña conexion entre ellas (Como si fuera uniceja)
    for (int i = 38; i < 48; i++) agregarArista(g, i, i + 1);
    agregarArista(g, e42, e49); agregarArista(g, e44, e49);
    agregarArista(g, e42, e43); agregarArista(g, e44, e43);
    agregarArista(g, e43, n72);

    //Ojos y Párpados
    //Este se encarga de conectar los bordes del ojo izquierdo 
    for (int i = 50; i < 57; i++) agregarArista(g, i, i + 1);
    agregarArista(g, o57, o50);
    agregarArista(g, o50, o58); agregarArista(g, o52, o58); agregarArista(g, o54, o58); agregarArista(g, o56, o58);
    
    agregarArista(g, e38, o50); agregarArista(g, e38, o51); agregarArista(g, e39, o51);
    agregarArista(g, e39, o59); agregarArista(g, e40, o59); agregarArista(g, o59, o52);
    agregarArista(g, e41, o52); agregarArista(g, e41, o53); agregarArista(g, e42, o53);
    agregarArista(g, e42, o54); agregarArista(g, e43, o54);

    //Este se encarga de conectar los bordes del ojo derecho
    for (int i = 61; i < 68; i++) agregarArista(g, i, i + 1);
    agregarArista(g, o68, o61);
    agregarArista(g, o61, o69); agregarArista(g, o63, o69); agregarArista(g, o65, o69); agregarArista(g, o67, o69);

    agregarArista(g, e44, o61); agregarArista(g, e44, o62); agregarArista(g, e45, o62);
    agregarArista(g, e45, o63); agregarArista(g, e46, o70); agregarArista(g, o70, o63);
    agregarArista(g, e47, o64); agregarArista(g, e48, o64); agregarArista(g, e48, o65);

    // Nariz
    agregarArista(g, n72, n73); agregarArista(g, n73, n74); agregarArista(g, n74, n75);
    agregarArista(g, n75, n76); agregarArista(g, n76, n77);
    
    // Conexión Ojos - Nariz
    agregarArista(g, o54, n72); agregarArista(g, o54, n73); agregarArista(g, o55, n73);
    agregarArista(g, o61, n72); agregarArista(g, o61, n73); agregarArista(g, o68, n73);

    // Lateral Nariz y Aletas
    agregarArista(g, n73, n78); agregarArista(g, n74, n78); agregarArista(g, n75, n79);
    agregarArista(g, n76, n80); agregarArista(g, n78, n79); agregarArista(g, n79, n80);
    agregarArista(g, n80, n77);

    agregarArista(g, n73, n81); agregarArista(g, n74, n81); agregarArista(g, n75, n82);
    agregarArista(g, n76, n83); agregarArista(g, n81, n82); agregarArista(g, n82, n83);
    agregarArista(g, n83, n77);

    //POMULOS Y MEJILLAS
    // Izquierda
    agregarArista(g, c1, o50);  agregarArista(g, c2, o50);  agregarArista(g, c2, p84);
    agregarArista(g, o50, p84); agregarArista(g, o57, p84); agregarArista(g, o57, p85);
    agregarArista(g, o55, p85); agregarArista(g, n78, p85);
    
    agregarArista(g, c3, p84);  agregarArista(g, c3, p86);  agregarArista(g, p84, p85);
    agregarArista(g, p85, p86); agregarArista(g, p85, n79);
    agregarArista(g, p86, p88); agregarArista(g, c4, p86);  agregarArista(g, c4, p87);
    agregarArista(g, p86, p87); agregarArista(g, p87, p89); agregarArista(g, p88, p89);
    agregarArista(g, c5, p87);  agregarArista(g, c6, p87);  agregarArista(g, c6, b96);

    // Derecha
    agregarArista(g, c19, o65); agregarArista(g, c18, o65); agregarArista(g, c18, p90);
    agregarArista(g, o65, p90); agregarArista(g, o66, p90); agregarArista(g, o66, p91);
    agregarArista(g, o68, p91); agregarArista(g, n81, p91);

    agregarArista(g, c17, p90); agregarArista(g, c17, p92); agregarArista(g, p90, p91);
    agregarArista(g, p91, p92); agregarArista(g, p91, n82);
    agregarArista(g, p92, p94); agregarArista(g, c16, p92); agregarArista(g, c16, p93);
    agregarArista(g, p92, p93); agregarArista(g, p93, p95); agregarArista(g, p94, p95);
    agregarArista(g, c15, p93); agregarArista(g, c14, p93); agregarArista(g, c14, b102);

    // Conexión Nariz a Boca
    agregarArista(g, n77, b98);
    agregarArista(g, n77, b99); agregarArista(g, n77, b100);

    agregarArista(g, p88, b97); agregarArista(g, p89, b96);
    agregarArista(g, p94, b101);agregarArista(g, p95, b102);

    //Este se encarga de conectar la parte interna de la boca
    for (int i = 96; i < 102; i++) agregarArista(g, i, i + 1);
    agregarArista(g, b102, b103); agregarArista(g, b103, b104); agregarArista(g, b104, b105);
    agregarArista(g, b105, b106); agregarArista(g, b106, b107); agregarArista(g, b107, b96);
    //Este se encarga de conectar los bordes de la boca
    for (int i = 108; i < 115; i++) agregarArista(g, i, i + 1);
    agregarArista(g, b115, b108);

    // Separación y Estructura Labial Interna
    agregarArista(g, b96, b108);  // Comisura Izq Exterior -> Interior
    agregarArista(g, b102, b112); // Comisura Der Exterior -> Interior
    agregarArista(g, b97, b109);  agregarArista(g, b98, b109);  agregarArista(g, b98, b110);
    agregarArista(g, b99, b110);  agregarArista(g, b100, b110); agregarArista(g, b100, b111);
    agregarArista(g, b101, b111);
    
    agregarArista(g, b107, b115); agregarArista(g, b106, b115); agregarArista(g, b106, b114);
    agregarArista(g, b105, b114); agregarArista(g, b104, b114); agregarArista(g, b104, b113);
    agregarArista(g, b103, b113);

    //Mentón, Mandíbula y Barbilla
    agregarArista(g, b107, m117); agregarArista(g, b106, m117); agregarArista(g, b105, m116);
    agregarArista(g, b104, m118); agregarArista(g, b103, m118);
    agregarArista(g, b96, c7);   agregarArista(g, b107, c7);   agregarArista(g, b102, c13);
    agregarArista(g, b103, c13);

    agregarArista(g, m116, m117); agregarArista(g, m116, m118);
    agregarArista(g, m117, m119); agregarArista(g, m118, m121);
    agregarArista(g, m119, m120); agregarArista(g, m121, m120);
    agregarArista(g, m120, m122); agregarArista(g, m120, m123);

    agregarArista(g, c7, m119);  agregarArista(g, c8, m119);  agregarArista(g, c8, m122);
    agregarArista(g, c9, m122);  agregarArista(g, c10, m122); agregarArista(g, c10, m123);
    agregarArista(g, c11, m123); agregarArista(g, c12, m121); agregarArista(g, c13, m121);

    //NUEVO: Agregamos aristas faltantes para terminar de rellenar los huecos faltantes
    // Cierre Frente Alta
    agregarArista(g, f30, f34);
    agregarArista(g, f32, f36);

    // Cierre Párpados y Cejas
    agregarArista(g, e40, o52);
    agregarArista(g, e45, o63);
    agregarArista(g, e46, o63);

    // Ojos (rellena el interior de cada ojo y la zona del parpado)
    agregarArista(g, e47, o70); agregarArista(g, o51, o58); agregarArista(g, o51, o59);
    agregarArista(g, o53, o58); agregarArista(g, o55, o58); agregarArista(g, o55, o60);
    agregarArista(g, o55, n78); agregarArista(g, o56, o60); agregarArista(g, o57, o58);
    agregarArista(g, o57, o60); agregarArista(g, o60, p85); agregarArista(g, o62, o69);
    agregarArista(g, o64, o69); agregarArista(g, o64, o70); agregarArista(g, o66, o69);
    agregarArista(g, o66, o71); agregarArista(g, o67, o71); agregarArista(g, o68, o69);
    agregarArista(g, o68, o71); agregarArista(g, o68, n81); agregarArista(g, o71, p91);

    // Boca (labios y apertura interior)
    agregarArista(g, p87, b96); agregarArista(g, p88, b98); agregarArista(g, p89, b97);
    agregarArista(g, p93, b102); agregarArista(g, p94, b100); agregarArista(g, p95, b101);
    agregarArista(g, b97, b108); agregarArista(g, b101, b112); agregarArista(g, b103, b112);
    agregarArista(g, b104, m116); agregarArista(g, b106, m116); agregarArista(g, b107, b108);
    agregarArista(g, b109, b115); agregarArista(g, b110, b113); agregarArista(g, b110, b114);
    agregarArista(g, b110, b115); agregarArista(g, b111, b113);

    // Nariz (aletas y union con la mejilla)
    agregarArista(g, e44, n72); agregarArista(g, n75, n78); agregarArista(g, n75, n81);
    agregarArista(g, n76, n79); agregarArista(g, n76, n82); agregarArista(g, n77, p88);
    agregarArista(g, n77, p94); agregarArista(g, n80, p85); agregarArista(g, n80, p86);
    agregarArista(g, n80, p88); agregarArista(g, n83, p91); agregarArista(g, n83, p92);
    agregarArista(g, n83, p94);

    // Menton y barbilla
    agregarArista(g, c7, m117); agregarArista(g, c10, m120); agregarArista(g, c11, m121);
    agregarArista(g, c13, m118); agregarArista(g, m116, m120); agregarArista(g, m117, m120);
    agregarArista(g, m118, m120); agregarArista(g, m119, m122); agregarArista(g, m121, m123);

    // Cejas, entrecejo y frente
    agregarArista(g, c1, e38); agregarArista(g, c19, e48); agregarArista(g, f35, e45);
    agregarArista(g, f37, e46); agregarArista(g, e43, e49);

    // Pomulos y mejillas
    agregarArista(g, c3, p85); agregarArista(g, c17, p91); agregarArista(g, p87, p88);
    agregarArista(g, p93, p94);

    // Frente
    agregarArista(g, c21, f37); agregarArista(g, c24, f32); agregarArista(g, c26, f30);
    agregarArista(g, c29, f33);
}

void triangulosHaloRostro(Grafo *halo_g){
    int capacidad = 1024; //Definimos la capacidad inicial de triangulos posibles
    free(tri_halo); //Liberamos memoria por si fue llamada otra vez
    tri_halo = (int *)malloc(sizeof(int) * 3 * capacidad);
    //Declaramos la memoria del arreglo (reserva 3 enteros por triangulo)
    num_tri_halo = 0; //Receteamos el numero de triangulos existentes

    //Busqueda exaustiva para los triangulos
    for(int i=0; i<halo_g->numNodos; i++){
        for(int j=i+1; j<halo_g->numNodos; j++){
            if(!conexion(halo_g,i,j)) continue; //Si no hay una conexion, continuamos con lo siguiente
            for(int k=j+1; k<halo_g->numNodos; k++){
                if(conexion(halo_g,i,k) && conexion(halo_g,j,k)){
                    //Verificamos si tenemos la capacidad suficiente para los triangulos
                    if(num_tri_halo >= capacidad){
                        capacidad *= 2;
                        tri_halo = (int *)realloc(tri_halo, sizeof(int) * 3 * capacidad);
                    }
                    tri_halo[3*num_tri_halo + 0] = i;
                    tri_halo[3*num_tri_halo + 1] = j;
                    tri_halo[3*num_tri_halo + 2] = k;
                    num_tri_halo++; //Incrementamos el numero de triangulos
                }
            }
        }
    }
}

void construirHaloFisicoRostro(){
    //PARAMETROS (en las mismas coordenadas del rostro)
    float cx = 0.0f, cy = -0.03f;      //Centro del halo (el mismo del rostro)
    float rInt = 0.72f, rExt = 0.82f;  
//Radio interior y exterior del anillo (la diferencia entre ambos da el grosor
//grosor = rExt-rInt)
    float largo = 1.02f;               //Distancia del centro a los picos del halo
    float anchoBase = 0.07f;           //Grosor inicial de los destellos
    float angulos[4] = {90.0f, 0.0f, 180.0f, 270.0f}; 
//Coordenadas en grados de donde saldran los picos

    gh = crearGrafo(256); //Creamos un nuevo grafo para el halo

    //1. CREACION DEL ANILLO CIRCULAR
    int ext[ROSTRO_HALO_SEG], inte[ROSTRO_HALO_SEG];
//Arreglos que guardan los indices de los nodos que se usaran para el contorno de la curva 
//del halo
    for(int i=0; i<ROSTRO_HALO_SEG; i++){
        float ang = 2.0f * ROSTRO_PI * i / ROSTRO_HALO_SEG; 
//Angulo que usamos para hacer el circulo(Como con el brillo del halo)
        ext[i]  = agregarNodo(gh, "Halo_Ext", cx + rExt*cosf(ang), cy + rExt*sinf(ang));
//Agregamos nodo externo
        inte[i] = agregarNodo(gh, "Halo_Int", cx + rInt*cosf(ang), cy + rInt*sinf(ang));
//Agregamos nodo interno del mismo lado que del nodo externo, solo que más cercano al centro    
    }

    //Conectamos todos los nodos del anillo 
    for(int i=0; i<ROSTRO_HALO_SEG; i++){
        int sig = (i + 1) % ROSTRO_HALO_SEG;
//Usamos el operador modulo para que el ultimo nodo se conecte con el primero
//usamos i+1 para que siempre sea el nodo que le sigue de i
        agregarArista(gh, ext[i],  ext[sig]);//Union de nodos de la Circunferencia exterior
        agregarArista(gh, inte[i], inte[sig]);//Union de nodos de la Circunferencia interior
        agregarArista(gh, ext[i],  inte[i]);//Union entre el nodo interior y exterior (union radial)
//La union radial convierte las lineas en triangulos
        agregarArista(gh, ext[i],  inte[sig]);
//Diagonal que parte cada cuadro de la union radial en 2 triangulo
    }

    //2. CREACION DE LOS DESTELLOS (LOS PICOS DEL HALO)
    float r0 = (rInt + rExt) / 2.0f; 
//Calcula el punto medio del radio del anillo, para ahí que crezcan los picos de forma estetica/natural
    for(int s=0; s<4; s++){
        float th = angulos[s] * ROSTRO_PI / 180.0f; 
//Convertimos los angulos del arreglo a radianes para ocuparlos en las funciones sinf y cosf
        float ux = cosf(th), uy = sinf(th);//Definimos el vector unitario de direccion principal
//Servira como flecha de longitud que apuntara de donde sale disparado el destello
        float vx = -uy,      vy = ux;//Aplicacion de rotación de 90 grados 
//Crea un vector perpendicular a 90 grados exactos del anterior 
//Esto servira para calcular el ancho del destello

        int izq[ROSTRO_HALO_NIVELES], der[ROSTRO_HALO_NIVELES];
        for(int k=0; k<ROSTRO_HALO_NIVELES; k++){
            float t = (float)k / ROSTRO_HALO_NIVELES;
//Variable de proporcion de 0 a 1 (Desde la base del destello hasta la punta de este)
            float a = r0 + t * (largo - r0);
//Distancia al centro del halo, en el que se colocará al nivel del destello
            float w = anchoBase * powf(1.0f - t, 2.0f);  
//Calcula el medio ancho del destello, usamos la funcion exponencial
//powf(float base,float exponente) para que el triangulo sea curvo al momento de que el grosor
//Baje de forma rapida

//Colocamos los nodos del halo hacia adelante, a lo largo del eje del destello (ux uy)
//segun la distancia a
//centro del nodo + distancia*coseno del angulo en radianes + ancho del destello             
            izq[k] = agregarNodo(gh, "Halo_Punta", cx + a*ux + w*vx, cy + a*uy + w*vy);

            der[k] = agregarNodo(gh, "Halo_Punta", cx + a*ux - w*vx, cy + a*uy - w*vy);
        }
        int punta = agregarNodo(gh, "Halo_Punta", cx + largo*ux, cy + largo*uy);

        //Pasamos los niveles del halo y vamos trazando los triangulos 
        for(int k=0; k<ROSTRO_HALO_NIVELES-1; k++){
            agregarArista(gh, izq[k], der[k]);    //Cruce entre nodo izquierdo y derecho(_)
            agregarArista(gh, izq[k], izq[k+1]);  
//Construccion vertical Lado izquierdo (|) 
            agregarArista(gh, der[k], der[k+1]);
//Construccion vertical Lado derecho (|)
            agregarArista(gh, izq[k], der[k+1]);  
//Diagonal (/)
        //FORMA EN QUE QUEDA
        // ___
        // |/| Asi pero alrevez
        }
        //Ultimo nivel y punta
        agregarArista(gh, izq[ROSTRO_HALO_NIVELES-1], der[ROSTRO_HALO_NIVELES-1]);
//Ultimo cruce del nodo izquierdo y derecho
        agregarArista(gh, izq[ROSTRO_HALO_NIVELES-1], punta);
//Conexion del ultimo nodo izquierdo con la punta
        agregarArista(gh, der[ROSTRO_HALO_NIVELES-1], punta);
//Conexion del ultimo nodo izquierdo con la punta
    }

    //Llamamos la función para guardar todos los triangulos en el arreglo triH()
    triangulosHaloRostro(gh);
}

void freeGrafoRostro(Grafo *fg){
    if (fg == NULL) return;
    for (int i = 0; i < fg->numNodos; i++){
        Arista *temp = fg->Nodos[i].list_aris;
        //Hacemos recorrido para vaciar todos los punteros de la lista de aristas
        while (temp != NULL){
            Arista *current = temp->next; //Desplasamiento a la siguiente arista o a NULL 
            free(temp); //Liberamos la arista 
            temp = current;
//Reasignamos a temp la siguiente arista para que la borre en la siguiente vuelta
        }
    }
    free(fg->Nodos); //Liberamos los nodos
    free(fg); //Liberamos el grafo
}

//Inicializa los grafos, triangulos, expresiones y parametros de combate del jefe
void inicializar_rostro_jefe(Jefe *j){
    //Si el puntero del jefe es nulo retornamos
    if (j == NULL) return;
    //Creamos y triangulamos el grafo del rostro si aun no existe
    if (j->rostro == NULL){
        j->rostro = crearGrafo(ROSTRO_MAX);
        Rostro(j->rostro);
        triangulosRostro(j->rostro);
    }
    //Construimos el grafo del halo fisico si aun no existe
    if (gh == NULL){
        construirHaloFisicoRostro();
    }
    //Configuramos estado inicial, fase y expresion neutra
    j->expresion = ROSTRO_NEUTRO;
    j->expresion_previa = ROSTRO_NEUTRO;
    j->apertura_boca = 0.0f;
    j->riendo = false;
    j->frame_risa = 0;
    j->t_risa = 0.0f;
    j->t_risa_inicio = 0.0f;
    j->fase = 1;
    j->t_disparo = 0.0f;
    j->intervalo_disparo = 1.4f;
    j->vel_bola = 300.0f;
    j->dano_bola = 1;
    mostrar_mallado_jefe = true;
    usarExpresionRostro(j, ROSTRO_NEUTRO);
}

//Libera toda la memoria dinamica asociada al rostro y halo del jefe
void liberar_rostro_jefe(Jefe *j){
    //Liberamos el grafo del rostro del jefe
    if (j != NULL && j->rostro != NULL){
        freeGrafoRostro(j->rostro);
        j->rostro = NULL;
    }
    //Liberamos el grafo global del halo
    if (gh != NULL){
        freeGrafoRostro(gh);
        gh = NULL;
    }
    //Liberamos los arreglos de indices de triangulos
    free(tri_rostro);
    tri_rostro = NULL;
    num_tri_rostro = 0;
    free(tri_halo);
    tri_halo = NULL;
    num_tri_halo = 0;
}

// --- ANIMACION ---

Texture2D animar_nave(Texturas *t,Nave *player, float dt){
	//SI LA VIDA DE LA NAVE LLEGO A CERO
	if (player->vida <= 0) {
        float intervalo_lose = 1.0f / 3.0f; //Intervalo cada tercio de segundo
        t_lose += dt;//En cada frame, sumamos lo que duro el frame anterior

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
        if(sprite_lose == 0) return t->nave_lose1;
        if(sprite_lose == 1) return t->nave_lose2;
        return t->nave_lose3; //Si no es la 1 y la 2 entonces mandamos la 3

    }
    //SI LA NAVE AUN TIENE VIDA
    float intervalo_nave = 1.0f / 6.0f; //Intervalo cada 1/6 de segundo  
    t_animar_nave += dt; //En cada frame, sumamos lo que duro el frame anterior

//Verificamos si el cronometro ya superó el tiempo de intervalo
    if(t_animar_nave >= intervalo_nave){  
    	t_animar_nave -= intervalo_nave; //Restamos el intervalo de 1/3 de segundo
    	N2 = !N2; //Intercambiamos el sprite que se este usando de la nave base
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

//Alterna los sprites del alien verde cada intervalo de tiempo
Texture2D animar_verde(Texturas *t, float dt) {
    static float cronometro = 0.0f;
    static bool frame2 = false;
    const float intervalo = 0.25f;

    cronometro += dt; //Le aumentamos al cronometro el tiempo transcurrido
    
    //Si ya superamos el intervalo de tiempo
    if (cronometro >= intervalo) {
        cronometro -= intervalo; //Le descontamos el intervalo
        frame2 = !frame2; //Cambiamos el estado del frame2
    }

    //Si el frame2 es true, usamos el frame2, si no, usamos el frame 1
    return frame2 ? t->verde_2 : t->verde_1;
}

//Alterna los sprites del alien amarillo cada intervalo de tiempo
Texture2D animar_amarillo(Texturas *t, float dt) {
    static float cronometro = 0.0f;
    static bool frame2 = false;
    const float intervalo = 0.25f;

    cronometro += dt;//Le aumentamos al cronometro el tiempo transcurrido
    
    //Si ya superamos el intervalo de tiempo
    if (cronometro >= intervalo) {
        cronometro -= intervalo;//Le descontamos el intervalo
        frame2 = !frame2;//Cambiamos el estado del frame2
    }
    //Si el frame2 es true, usamos el frame2, si no, usamos el frame 1
    return frame2 ? t->amarillo_2 : t->amarillo_1;
}

//Regresa todos los nodos del rostro del jefe a su posicion base
void resetBaseRostro(Jefe *j){
    Grafo *g = j->rostro;
    if (g == NULL) return;
    //Copiamos coordenadas base a las coordenadas deformadas
    for(int i=0; i<g->numNodos; i++){
        g->Nodos[i].xNew = g->Nodos[i].xBase;
        g->Nodos[i].yNew = g->Nodos[i].yBase;
    }
    j->apertura_boca = 0.0f; //Al volver a la base la boca tambien queda cerrada
}

//Aplica deformacion de ceño fruncido normal o intenso en el rostro del jefe
void usarCenoRostro(Jefe *j, int intenso){
    Grafo *g = j->rostro;
    if (g == NULL) return;
    float dInt  = 0.050f; //Para que bajen las cejas internas (Nodos 42 y 44)
    float dMidI = 0.035f; //Para que bajen los nodos 41 y 45
    float dMid  = 0.010f; //Para que bajen los nodos 40 y 46
    float sMidE = 0.015f; //Para que suban los nodos  39 y 47
    float sExt  = 0.035f; //Para que suban las puntas externas (38 y 48)

    if(intenso){ //Ceño del Enojado en Range Mode: la ceja queda mas inclinada
        dInt=0.065f; dMidI=0.060f; dMid=0.035f; sMidE=0.050f; sExt=0.075f;
    }

    //Ceja izquierda
    g->Nodos[42].xNew = g->Nodos[42].xBase + 0.015f; //Se acerca al centro
    g->Nodos[42].yNew = g->Nodos[42].yBase - dInt;
    g->Nodos[41].yNew = g->Nodos[41].yBase - dMidI;
    g->Nodos[40].yNew = g->Nodos[40].yBase - dMid;
    g->Nodos[39].yNew = g->Nodos[39].yBase + sMidE;
    g->Nodos[38].yNew = g->Nodos[38].yBase + sExt;
    //Ceja derecha (espejo)
    g->Nodos[44].xNew = g->Nodos[44].xBase - 0.015f;
    g->Nodos[44].yNew = g->Nodos[44].yBase - dInt;
    g->Nodos[45].yNew = g->Nodos[45].yBase - dMidI;
    g->Nodos[46].yNew = g->Nodos[46].yBase - dMid;
    g->Nodos[47].yNew = g->Nodos[47].yBase + sMidE;
    g->Nodos[48].yNew = g->Nodos[48].yBase + sExt;
    //Entrecejo
    g->Nodos[43].yNew = g->Nodos[43].yBase - (intenso ? 0.045f : 0.020f);
//Si esta en el modo intenso, bajamos levemente el tabique para que no choque con el entrecejo
    if(intenso) g->Nodos[72].yNew = g->Nodos[72].yBase - 0.030f;
}

//Abre la mandibula y labios de forma vertical manteniendo la geometria del grafo
void abrirBocaRostro(Jefe *j, float apertura){
    Grafo *g = j->rostro;
    if (g == NULL || apertura <= 0.0f) return;
    j->apertura_boca = apertura;

    //Cada nodo baja una fraccion de "apertura": el centro baja completo y hacia los lados/abajo baja menos
    //De esta forma los triangulos se estiran sin invertirse (los nodos de abajo nunca suben por encima de los de arriba)
    static const int   nodo[] = { 103,  104,  105,  106,  107,   113,  114,  115,   //Labio inferior (exterior e interior)
                                  116,  117,  118,  119,  120,  121,  122,  123,    //Menton
                                  10,   9,    11,   8,    12,   7,    13,   6,  14 }; //Contorno de la barbilla y mandibula
    static const float peso[] = { 0.60f,0.90f,1.00f,0.90f,0.60f, 0.90f,1.00f,0.90f,
                                  1.00f,1.00f,1.00f,0.85f,0.85f,0.85f,0.70f,0.70f,
                                  0.60f,0.55f,0.55f,0.45f,0.45f,0.30f,0.30f,0.10f,0.10f };
    int total = sizeof(nodo)/sizeof(nodo[0]);
    for(int i=0; i<total; i++){
        g->Nodos[nodo[i]].yNew -= apertura * peso[i];
    }
}

//Acomoda los nodos superiores e inferiores de los labios sobre una curva eliptica
static void elipseBocaRostro(Grafo *g, int izq,int der,int cima,int fondo,const int *arriba,int na,const int *abajo,int nb){
    Nodo *N = g->Nodos;
    float cy = (N[cima].yNew + N[fondo].yNew)/2.0f; //Centro vertical de la boca
    float ry = (N[cima].yNew - N[fondo].yNew)/2.0f; //Radio vertical
    float rx = N[der].xNew;                         //Radio horizontal (mitad del ancho)
    N[izq].yNew = cy; //Las comisuras quedan a media altura, como los costados de un circulo
    N[der].yNew = cy;
    for(int i=0;i<na;i++){
        float u = N[arriba[i]].xNew / rx; if(u>1.0f) u=1.0f; if(u<-1.0f) u=-1.0f;
        N[arriba[i]].yNew = cy + ry*sqrtf(1.0f-u*u); //Ecuacion de la elipse: parte de arriba
    }
    for(int i=0;i<nb;i++){
        float u = N[abajo[i]].xNew / rx; if(u>1.0f) u=1.0f; if(u<-1.0f) u=-1.0f;
        N[abajo[i]].yNew = cy - ry*sqrtf(1.0f-u*u); //Ecuacion de la elipse: parte de abajo
    }
}

//Abre la boca del rostro con forma circular/ovalada estrechando las comisuras
void abrirBocaCircularRostro(Jefe *j, float apertura){
    Grafo *g = j->rostro;
    if (g == NULL || apertura <= 0.0f) return;
    j->apertura_boca = apertura;

    //--- 1) Estrechar la boca (nodos 96 a 115: labios exteriores e interiores) ---
    float estrecho = 1.0f - 1.6f*apertura; //Con apertura 0.12 la boca queda al 81% de su ancho
    for(int i=96; i<=115; i++){
        g->Nodos[i].xNew *= estrecho;
    }

    //--- 2) y 3) Mover los nodos de los labios y el menton en Y ---
    //peso > 0: el nodo BAJA peso*apertura. peso < 0: el nodo SUBE.
    static const int   nodo[] = { 96,   102,  108,  112,                          //Comisuras (exterior e interior)
                                  98,   99,   100,  109,  110,  111,               //Labio superior (sube un poco al centro)
                                  103,  104,  105,  106,  107,   113,  114,  115,  //Labio inferior (exterior e interior)
                                  116,  117,  118,  119,  120,  121,  122,  123,    //Menton
                                  10,   9,    11,   8,    12,   7,    13,   6,  14 }; //Contorno de la barbilla y mandibula
    static const float peso[] = { 0.50f,0.50f,0.50f,0.50f,
                                 -0.15f,-0.30f,-0.15f,-0.20f,-0.30f,-0.20f,
                                  0.85f,0.97f,1.00f,0.97f,0.85f, 0.95f,1.00f,0.95f,
                                  1.00f,1.00f,1.00f,0.90f,0.90f,0.90f,0.75f,0.75f,
                                  0.65f,0.60f,0.60f,0.50f,0.50f,0.30f,0.30f,0.10f,0.10f };
    int total = sizeof(nodo)/sizeof(nodo[0]);
    for(int i=0; i<total; i++){
        g->Nodos[nodo[i]].yNew -= apertura * peso[i];
    }

    //--- 4) Redondear: los contornos de los labios (exterior e interior) se acomodan sobre una elipse ---
    static const int extArriba[]={97,98,100,101}, extAbajo[]={103,104,106,107};
    static const int intArriba[]={109,111},       intAbajo[]={113,115};
    elipseBocaRostro(g, 96,102,99,105,extArriba,4,extAbajo,4);   //Labios (contorno exterior)
    elipseBocaRostro(g, 108,112,110,114,intArriba,2,intAbajo,2); //Interior de la boca
    //Las comisuras interiores quedan a la misma altura que las exteriores (evita triangulos invertidos en las esquinas)
    g->Nodos[108].yNew = g->Nodos[96].yNew;
    g->Nodos[112].yNew = g->Nodos[102].yNew;
}

//Selecciona y aplica una expresion facial predefinida al rostro del jefe
void usarExpresionRostro(Jefe *j, ExpresionRostro n){
    Grafo *g = j->rostro;
    if (g == NULL) return;
    resetBaseRostro(j);
    j->expresion = (int)n;
    if(!j->riendo) j->expresion_previa = (int)n;
    switch(n){
    case ROSTRO_NEUTRO:
    break;

    case ROSTRO_FELIZ:
    //Elevamos las comisuras de la boca 
    g->Nodos[96].yNew += 0.05f;  // Comisura Izq
    g->Nodos[102].yNew += 0.05f; // Comisura Der
    g->Nodos[108].yNew += 0.04f; // Boca Int Izq
    g->Nodos[112].yNew += 0.04f; // Boca Int Der
    //Elevamos ligeramente las cejas
    g->Nodos[38].yNew += 0.02f; //Ceja izquierda externa  
    g->Nodos[48].yNew += 0.02f; //Ceka derecha externa 

    //Curvamos labios
    g->Nodos[105].yNew -= 0.03f; // Centro Labio Inf

    // Elevamos cejas
    g->Nodos[38].yNew += 0.02f;  // Ceja Izq Ext
    g->Nodos[48].yNew += 0.02f;  // Ceja Der Ext
    break;

    case ROSTRO_TRISTE:
    //Fruncimos cejas para el entrecejo
    g->Nodos[42].yNew += 0.04f;  // Ceja Izq Int
    g->Nodos[44].yNew += 0.04f;  // Ceja Der Int
    g->Nodos[38].yNew -= 0.03f;  // Ceja Izq Ext
    g->Nodos[48].yNew -= 0.03f;  // Ceja Der Ext

    //Hacemos mueca triste
    g->Nodos[96].yNew -= 0.06f;  // Comisura Izq
    g->Nodos[102].yNew -= 0.06f; // Comisura Der
    g->Nodos[108].yNew -= 0.05f;
    g->Nodos[112].yNew -= 0.05f;

    //Bajamos parpados
    g->Nodos[59].yNew -= 0.02f;
    g->Nodos[70].yNew -= 0.02f;
    break;

    case ROSTRO_ENOJADO:
    //Fruncimos y bajamos la parte interior cejas
    // Ceja Izq Int baja y se acerca al centro
    g->Nodos[42].yNew -= 0.05f;  
    g->Nodos[42].xNew += 0.02f; 
    // Ceja Der Int baja y se acerca al centro
    g->Nodos[44].yNew -= 0.05f;  
    g->Nodos[44].xNew -= 0.02f; 
    
    //Elevamos parte exterior de las cejas
    g->Nodos[38].yNew += 0.03f;  
    g->Nodos[48].yNew += 0.03f;  

    //Apretamos labios
    g->Nodos[99].yNew -= 0.02f;  // Arco de Cúpido baja
    g->Nodos[105].yNew += 0.02f; // Labio inferior
    g->Nodos[96].yNew -= 0.03f;  // Comisura Izq
    g->Nodos[102].yNew -= 0.03f; // Comisura Der
    //NUEVO
    g->Nodos[108].yNew -= 0.03f;
    g->Nodos[112].yNew -= 0.03f;
    g->Nodos[43].yNew -= 0.02f;
    break;

    case ROSTRO_BOCA_ABIERTA:
    abrirBocaCircularRostro(j, 0.10f);
    break;
    }

    if (n != ROSTRO_FELIZ && n != ROSTRO_BOCA_ABIERTA){
        if (j->fase >= 4){
            usarCenoRostro(j, 1);
            if (n == ROSTRO_ENOJADO){
                g->Nodos[99].yNew += 0.02f;  // Arco de Cúpido baja
                g->Nodos[105].yNew -= 0.02f; // Labio inferior  
            }
        } else if (j->fase == 3){
            usarCenoRostro(j, 0);
            if (n == ROSTRO_ENOJADO){
                g->Nodos[99].yNew += 0.02f;  // Arco de Cúpido baja
                g->Nodos[105].yNew -= 0.02f; // Labio inferior  
            }
        }
    }
}

//Aplica un cuadro especifico de la animacion de risa del jefe
void aplicarFrameRisaJefe(Jefe *j, int frame){
    if (j == NULL || j->rostro == NULL) return;
    usarExpresionRostro(j, ROSTRO_FELIZ);
    abrirBocaRostro(j, frame == 0 ? ROSTRO_RISA_ABIERTA_MAX : ROSTRO_RISA_ABIERTA_MIN);
}

//Inicia el sonido y la animacion de risa del jefe
void iniciarRisaJefe(Jefe *j, Audio *a){
    if (j == NULL || a == NULL || j->riendo) return;
    StopSound(a->risa_jefe);
    PlaySound(a->risa_jefe);
    j->riendo = true;
    j->frame_risa = 0;
    j->t_risa = 0.0f;
    j->t_risa_inicio = (float)GetTime();
    j->expresion_previa = j->expresion;
    aplicarFrameRisaJefe(j, j->frame_risa);
}

//Detiene la risa del jefe y opcionalmente restaura la expresion previa
void detenerRisaJefe(Jefe *j, Audio *a, int restaurar){
    if (j == NULL) return;
    if (a != NULL) StopSound(a->risa_jefe);
    if (!j->riendo) return;
    j->riendo = false;
    j->t_risa = 0.0f;
    if (restaurar){
        usarExpresionRostro(j, (ExpresionRostro)j->expresion_previa);
    }
}

//Actualiza el estado y los cuadros de risa del jefe sincronizados con el audio
void actualizarRisaJefe(Jefe *j, Audio *a, float dt){
    if (j == NULL || !j->riendo || a == NULL) return;
    float transcurrido = (float)GetTime() - j->t_risa_inicio;
    if (transcurrido > 0.30f && !IsSoundPlaying(a->risa_jefe)){
        detenerRisaJefe(j, a, 1);
        return;
    }
    if (transcurrido < ROSTRO_RISA_SILENCIO_S){
        usarExpresionRostro(j, (ExpresionRostro)j->expresion_previa);
        return;
    }
    j->t_risa += dt;
    while (j->t_risa >= ROSTRO_RISA_FRAME_S){
        j->t_risa -= ROSTRO_RISA_FRAME_S;
        j->frame_risa = !j->frame_risa;
    }
    aplicarFrameRisaJefe(j, j->frame_risa);
}

//Actualiza fase, velocidad, cadencia y expresion del jefe segun su vida actual
void actualizarFaseJefe(Jefe *j){
    if (j == NULL) return;
    int nueva_fase = 1;
    if (j->vida <= 25){
        nueva_fase = 4;
    } else if (j->vida <= 50){
        nueva_fase = 3;
    } else if (j->vida <= 75){
        nueva_fase = 2;
    } else {
        nueva_fase = 1;
    }

    int cambio_fase = (nueva_fase != j->fase);
    j->fase = nueva_fase;

    if (j->fase == 1){
        j->movimiento = 140.0f;
        j->intervalo_disparo = 1.40f;
        j->vel_bola = 300.0f;
        if (cambio_fase && !j->riendo) usarExpresionRostro(j, ROSTRO_NEUTRO);
    } else if (j->fase == 2){
        j->movimiento = 200.0f;
        j->intervalo_disparo = 1.10f;
        j->vel_bola = 360.0f;
        if (cambio_fase && !j->riendo) usarExpresionRostro(j, ROSTRO_ENOJADO);
    } else if (j->fase == 3){
        j->movimiento = 270.0f;
        j->intervalo_disparo = 0.75f;
        j->vel_bola = 440.0f;
        if (cambio_fase && !j->riendo) usarExpresionRostro(j, ROSTRO_ENOJADO);
    } else {
        j->movimiento = 350.0f;
        j->intervalo_disparo = 0.50f;
        j->vel_bola = 520.0f;
        if (cambio_fase && !j->riendo) usarExpresionRostro(j, ROSTRO_ENOJADO);
    }
}

// --- MOVIMIENTO ---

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

void mover_verde(Verde *alien, Nave *player, int dano_nave, float dt){
	//Si esta el struct o su vida llego a 0 retornamos
	if (alien == NULL || alien->vida <= 0) return;
	//Desplazamiento del alien verde y coordenadas 
    alien->dx = alien->dir_x * alien->velocidad;
    alien->x += alien->dx * dt;

    //Al tocar borde izquierdo o derecho, cambia direccion y baja una casilla
    //Si llego al borde izquiero
    if (alien->x <= 0.0f) {
        alien->x = 0.0f; //Marcamos tope
        alien->dir_x = 1; //Cambiamos de dirección
        alien->y += alien->dy; //Baja una fila
    } 
    //Si llego al borde derecho
    else if (alien->x + alien->ancho >= W_ANCHO) {
        alien->x = W_ANCHO - alien->ancho; //Marcamos el tope
        alien->dir_x = -1; //Cambiamos de direccion
        alien->y += alien->dy; //Baja una fila
    }

    if (alien->y > W_ALTO) {
        alien->activo = false;
        alien->vida = 0;
        return;
    }

    //Si esta la nave la nave aun con vida y el escudo esta desactivado
    if (player != NULL && player->vida > 0 && !escudo) {
    	//Creamos rectangulos de colision
        Rectangle r_alien = { alien->x, alien->y, alien->ancho, alien->alto };
        Rectangle r_nave  = { player->x, player->y, player->ancho, player->alto };
        
        //Si hay una colision entre esos dos rectangulos
        if (CheckCollisionRecs(r_alien, r_nave)) {
            player->vida -= dano_nave; //La nave recibe el daño
            if (player->vida < 0) player->vida = 0;
//Si se pasa de la vida de la nave, la ponemos en cero
            alien->vida = 0; //Marcamos la vida del alien en 0
        }
    }
}

void mover_amarillo(Amarillo *alien, Bala balas[], Texturas *t, float dt){
//Si no hay alien, no esta activo o no tiene vida, retornamos
	if (alien == NULL || !alien->activo || alien->vida <= 0) return;
//Movimiento del alien y coordenadas de este
    alien->dx = alien->dir_x * alien->velocidad;
    alien->x += alien->dx * dt;
    //Si llego al borde izquierdo 
    if (alien->x <= 0.0f) {
//No le restamos su ancho ya que su origen esta a la izquierda 
        alien->x = 0.0f;
        alien->dir_x = 1; //Cambiamos la direccion
    } 
//Si el alien llego al borde derecho
    else if (alien->x + alien->ancho >= W_ANCHO) {
        alien->x = W_ANCHO - alien->ancho;
        alien->dir_x = -1; //Cambiamos la direccion
    }

    // Temporizador de disparo hacia abajo 
    alien->t_disparo += dt;
    //Si ya rebasamos el tiempo de intervalo
    if (alien->t_disparo >= alien->intervalo) {
        alien->t_disparo = 0.0f; //Reiniciamos tiempo de intervalo
        //Creamos las dimensiones de la bala
        float w = t->amarillo_bala.width * 0.02f;
        float h = t->amarillo_bala.height * 0.02f;
        //Coordenadas de la bala
        float bx = alien->x + alien->ancho * 0.5f - w * 0.5f;
        float by = alien->y + alien->alto;
        //Mandamos a crear la bala del alien
        crear_bala(balas, bx, by, 1.0f, alien->vel_disparo, w, h);
    }
}

//Desplaza horizontalmente al jefe rebotando en los bordes de la ventana
void mover_jefe(Jefe *j, float dt){
    if (j == NULL || j->vida <= 0) return;
    if (j->dx == 0.0f) j->dx = 1.0f;
    j->x += j->dx * j->movimiento * dt;
    //Cambiamos direccion al llegar a los limites izquierdo o derecho
    if (j->x <= 0.0f){
        j->x = 0.0f;
        j->dx = 1.0f;
    } else if (j->x + j->ancho >= W_ANCHO){
        j->x = W_ANCHO - j->ancho;
        j->dx = -1.0f;
    }
}

void mover_bolas_jefe(BolaJefe bolas[], int max_bolas, float dt) {
    //Si no hay bolas del jefe, retornamos
    if (bolas == NULL) return;
    //Recorrido de la lista de bolas
    for (int i = 0; i < max_bolas; i++) {
        //Si la bola no esta activa vamos a la siguiente
        if (!bolas[i].activo) continue;
        //Calculamos desplazamiento de la bola
        bolas[i].x += bolas[i].dx * bolas[i].velocidad * dt;
        bolas[i].y += bolas[i].dy * bolas[i].velocidad * dt;

        //Se desactiva si sale por la parte inferior de la ventana
        if (bolas[i].y > W_ALTO) {
            bolas[i].activo = false;
        }
    }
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
	if(balas[i].y + balas[i].alto < 0.0f || balas[i].y > W_ALTO) 
		balas[i].activo = false;
	}
}

void disparo_doble(Nave *p, Bala balas[], Texturas *t,
                    Audio *audio, float dt){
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
        float w = t->nave_bala.width * 0.06f;
        float h = t->nave_bala.height * 0.06f;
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

void usar_escudo(Nave *player, float dt){
	static float t_activo;//Cronometro para el el tiempo activo del escudo
	static float t_enfriamiento;//Cronometro para el tiempo de enfriamiento

	//Si no existe la nave o la vida es 0 apagamos el escudo
	if (player == NULL || player->vida <= 0) {
        escudo = false;
        t_activo = 0.0f;
        return;
    }
    //Si el escudo esta activo verificamos su duracion
    if (escudo) {
        t_activo -= dt; //Le restamos el tiempo del ultimo frame
        if (t_activo <= 0.0f) { //Si el tiempo de uso se acabo
            escudo = false; //Lo desactivamos
//Reiniciamos el tiempo activo a 0 y empezamos tiempo de enfriamiento            
            t_activo = 0.0f; 
            t_enfriamiento = ENFRIAMIENTO;
        }
        else return; //Si el escudo no ha pasado su limite seguimos 
    }

    //Si el enfriamiento esta activado
    if (t_enfriamiento > 0.0f) {
        t_enfriamiento -= dt; //Descontamos tiempo de recarga
//Si el tiempo de enfriamiento se acabo, igualamos a 0 y permitimos
//El uso del escudo
        if (t_enfriamiento < 0.0f) t_enfriamiento = 0.0f;
        else return; //Si no se ha acabado, retornamos, impidiendo su uso
    }

    //Si se presiona la E, habilitamos escudo
    if (IsKeyPressed(KEY_E)) {
        escudo = true;
        t_activo = DURACION; //Iniciamos contador de duracion
    }
}

// --- HITBOX ---

Rectangle hitbox_nave(Nave *player) {
    //Si la nave no fue creada y su vida esta en cero
    if (player == NULL || player->vida <= 0) {
//Retornamos un rectangulo que no ocupe espacio
        return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f };
    }
//Si la nave esta creada y aún tiene vida, retornamos su hitbox
    return (Rectangle){ player->x, player->y, 
    player->ancho*0.65, player->alto*0.65};
}

Rectangle hitbox_verde(Verde *alien) {
//Si el alien aún no existe, como la funcion siempre debe de retornar 
//un rectangulo, retornamos un rectangulo que no ocupe espacio 
    if (alien == NULL) return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f };
//Si el alien existe, devolvemos el rectangulo a corde a sus dimensiones
//Y coordenadas
    return (Rectangle){ alien->x, alien->y, alien->ancho, alien->alto };
}

Rectangle hitbox_amarillo(Amarillo *alien) {
//Si el alien aún no existe, como la funcion siempre debe de retornar 
//un rectangulo, retornamos un rectangulo que no ocupe espacio 
    if (alien == NULL) return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f };
//Si el alien existe, devolvemos el rectangulo a corde a sus dimensiones
//Y coordenadas
    return (Rectangle){ alien->x, alien->y, alien->ancho, alien->alto };
}

Rectangle hitbox_asteroide(Asteroide *asteroide) {
    //Si no esta el asteroide o ya no esta vivo
    if (asteroide == NULL || !asteroide->activo || asteroide->vida <= 0) {
        //Devolvemos rectangulo sin espacio
        return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f }; 
    }

//Ligeramente más justa que el sprite completo (85%) para evitar roces injustos
    float margen = 0.85f;
    float hb_w = asteroide->ancho * margen;
    float hb_h = asteroide->alto  * margen;
    float hb_x = asteroide->x + (asteroide->ancho - hb_w) * 0.5f;
    float hb_y = asteroide->y + (asteroide->alto  - hb_h) * 0.5f;

    return (Rectangle){ hb_x, hb_y, hb_w, hb_h };
}

//Calcula el rectangulo de colision de una bola lanzada por el jefe
Rectangle hitbox_bola_jefe(float x, float y, float ancho, float alto) {
    if (ancho <= 0.0f || alto <= 0.0f) {
        return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f };
    }

    float escala = 0.80f;
    float hb_w = ancho * escala;
    float hb_h = alto  * escala;
    float hb_x = x + (ancho - hb_w) * 0.5f;
    float hb_y = y + (alto  - hb_h) * 0.5f;

    return (Rectangle){ hb_x, hb_y, hb_w, hb_h };
}

//Calcula el rectangulo de colision del jefe
Rectangle hitbox_jefe(Jefe *j){
    if (j == NULL || j->vida <= 0 || j->ancho <= 0.0f || j->alto <= 0.0f){
        return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f };
    }
    float margen_x = 0.78f;
    float margen_y = 0.82f;
    float hb_w = j->ancho * margen_x;
    float hb_h = j->alto * margen_y;
    float hb_x = j->x + (j->ancho - hb_w) * 0.5f;
    float hb_y = j->y + (j->alto - hb_h) * 0.5f;
    return (Rectangle){ hb_x, hb_y, hb_w, hb_h };
}

void colisiones(Nave *player, Verde verdes[], Amarillo amarillos[],
                Bala balas[], BolaJefe bolas_jefe[], Asteroide asteroides[],
                int max_asteroides, Jefe *jefe, Audio *audio,
                Estadistica *stats, Historial **registro){
	//Verifica si el arreglo de balas existe, de no ser el caso retornamos
	if (balas == NULL) return;
	
	//Obtenemos la hitbox de la nave
    Rectangle r_nave = hitbox_nave(player);
    //
    Vector2 centro_escudo = { 0.0f, 0.0f };
    if (player != NULL) {
        centro_escudo.x = player->x + player->ancho * 0.5f;
        centro_escudo.y = player->y + player->alto * 0.5f;
    }

    //Recorrido del arreglo de balas
    for (int i = 0; i < BALAS; i++) {
        //Si la bala no esta activa la saltamos
        if (!balas[i].activo) continue;
        //Obtenemos la hitbox de la bala
        Rectangle r_bala = { balas[i].x, balas[i].y, balas[i].ancho, balas[i].alto };
        //SI LA BALA ES DE LA NAVE CHECAMOS COLISIONES
//-----------------------------------------------------------------------        
        if (balas[i].nave) {
            //Colision bala contra alien verde
            for (int j = 0; verdes != NULL && j < MAX_VERDES; j++) {
            Verde *verde = &verdes[j];
            if (verde != NULL && verde->activo &&verde->vida > 0) {
            	//Sacamos la hitbox del alien verde
                Rectangle r_verde = hitbox_verde(verde);
                //Si hubo colision con el alien verde
                if (CheckCollisionRecs(r_bala, r_verde)) {
                    balas[i].activo = false; //Descativamos la bala
                    verde->vida--; //Le restamos la vida
                    //Vemos si su vida llego a su fin lo desactivamos
                    if (verde->vida <= 0) {
                    	verde->vida = 0;
                    	verde->activo = false;
                    	registrar_eliminacion(stats, registro, "Alien Verde");
                    	} 
                    //Ejecutamos audio si esta disponible
                    if (audio != NULL) PlaySound(audio->impacto_disparo);
                    break;
                }
            }
            }
            if (!balas[i].activo) continue;
            //Colision bala contra alien amarillo
            for (int j = 0; amarillos != NULL && j < MAX_AMARILLOS; j++) {
            Amarillo *amarillo = &amarillos[j];
            if (amarillo != NULL && amarillo->activo && amarillo->vida > 0) {
                //Sacamos la hitbox del alien amarillo
                Rectangle r_amarillo = hitbox_amarillo(amarillo);
                //Si hubo colision 
                if (CheckCollisionRecs(r_bala, r_amarillo)) {
                    balas[i].activo = false; //Descativamos bala
                    amarillo->vida--; //Restamos vida 
                    //Si su vida llego a su fin la desactivamos
                    if (amarillo->vida <= 0) {
                        amarillo->vida = 0;
                        amarillo->activo = false;
                        registrar_eliminacion(stats, registro, "Alien Amarillo");
                    }
                    if (audio != NULL) PlaySound(audio->impacto_disparo);
                    break;
                }
            }
            }
            if (!balas[i].activo) continue;
            if (asteroides != NULL && max_asteroides > 0) {
                for (int j = 0; j < max_asteroides; j++) {
                    Asteroide *ast = &asteroides[j];
                    if (ast->activo && ast->vida > 0) {
                        Rectangle r_ast = hitbox_asteroide(ast);
                        if (CheckCollisionRecs(r_bala, r_ast)) {
                            balas[i].activo = false;
                            ast->vida--;
                            if (ast->vida <= 0) {
                                ast->vida = 0;
                                ast->activo = false;
                            }
                            if (audio != NULL) PlaySound(audio->impacto_disparo);
                            break;
                        }
                    }
                }
            }
            if (!balas[i].activo) continue;
            if (jefe != NULL && jefe->vida > 0){
                Rectangle r_jefe = hitbox_jefe(jefe);
                if (CheckCollisionRecs(r_bala, r_jefe)){
                    balas[i].activo = false;
                    jefe->vida--;
                    if (jefe->vida <= 0){
                        jefe->vida = 0;
                        registrar_eliminacion(stats, registro, "Alien Jefe");
                        if (audio != NULL) PlaySound(audio->jefe_eliminacion);
                    } else {
                        actualizarFaseJefe(jefe);
                        if (audio != NULL) PlaySound(audio->impacto_disparo);
                    }
                    continue;
                }
            }
//-----------------------------------------------------------------------
        //SI ES DE LA BALA ENEMIGA
        } else {
            
            if (player != NULL && player->vida > 0) {
                //Si hubo colision con el escudo activo
                if (escudo && CheckCollisionCircleRec(centro_escudo, RADIO, r_bala)) {
           //Desactivamos la bala y ejecutamos sonido de colision
                    balas[i].activo = false; 
                    if (audio != NULL) PlaySound(audio->impacto_disparo);
                    continue;
                }
                //Si hubo colision sin escudo
                if (!escudo && CheckCollisionRecs(r_bala, r_nave)) {
                    balas[i].activo = false; //Desactivamos la bala
                    int dano = 1;
                    player->vida -= dano; //Le restamos el daño recibido
                    if (player->vida < 0) player->vida = 0;
                    //Emitimos sonido de impacto
                    if (audio != NULL) PlaySound(audio->impacto_disparo);
                    continue;
                }
            }
        }
    }

    if (bolas_jefe != NULL && player != NULL && player->vida > 0) {
        for (int i = 0; i < MAX_BOLAS_JEFE; i++) {
            if (!bolas_jefe[i].activo) continue;
            Rectangle r_bola = hitbox_bola_jefe(bolas_jefe[i].x, bolas_jefe[i].y,
                                                bolas_jefe[i].ancho, bolas_jefe[i].alto);
            if (escudo && CheckCollisionCircleRec(centro_escudo, RADIO, r_bola)) {
                bolas_jefe[i].activo = false;
                if (audio != NULL) PlaySound(audio->impacto_disparo);
                continue;
            }
            if (!escudo && CheckCollisionRecs(r_bola, r_nave)) {
                bolas_jefe[i].activo = false;
                int dano = (bolas_jefe[i].dano > 0) ? bolas_jefe[i].dano : 1;
                player->vida -= dano;
                if (player->vida < 0) player->vida = 0;
                if (audio != NULL) PlaySound(audio->impacto_disparo);
            }
        }
    }

}

// --- SPAWN Y GENERADOR ---
void spawn_verde(Verde *alien, int dir_x, float vel, float paso_y){
	//Si no existe el struct aun retornamos
	if (alien == NULL) return;
	//Definimos vida y lo activamis
	alien->activo = true;
    alien->vida = 1;
    //Donde empieza y como se desplaza
    alien->y = 0.0f;
    alien->dy = paso_y;
//Si la dir_x da positivo se desplazara a la derecha, si no, a la izquierda    
    if(dir_x >= 0) alien->dir_x = 1;
    else alien->dir_x = -1;
    //Asignamos velocidad
    alien->velocidad = vel;
    //Vemos si el alien va para la derecha o izquierda
    if(alien->dir_x > 0) alien->x = 0.0f;
    else alien->x = W_ANCHO - alien->ancho;
//Definimos la velocidad del alien
    alien->dx = alien->dir_x * alien->velocidad;
}

void spawn_amarillo(Amarillo *alien, int dir_x, float vel,float vel_bala,
					float intervalo, int dano_disparo){
	//Si no esta el struct listo retornamos
	if(alien == NULL) return;
	//Inicializamos los datos del alien
    alien->vida = 1;
    alien->activo = true;
    alien->y = 0.0f;
    alien->dy = 0.0f;
//Si la dir_x da positivo se desplazara a la derecha, si no, a la izquierda
    if(dir_x >= 0) alien->dir_x = 1;
    else alien->dir_x = -1;
//Velocidad del alien y en que coordenada se encuentra
    alien->velocidad = vel;
//Si el alien va hacia la derecha, empieza desde el borde izquierdo
    if(alien->dir_x > 0) alien->x = 0.0f;
//Si va a la izquierda, empieza desde el borde derecho
    else alien->x = W_ANCHO - alien->ancho;
    
    //Desplazamiento del alien
    alien->dx = alien->dir_x * alien->velocidad;
    //Velocidad de sus disparos
    alien->vel_disparo = vel_bala;
    //Intervalos entre cada disparo
    alien->intervalo = intervalo;
    //Tiempo del ultimo disparo
    alien->t_disparo = 0.0f;
    //Daño del disparo
    alien->disparo = dano_disparo;
}

//Crea una bola proyectil del jefe (azul en fase base o roja en fase avanzada)
void spawn_bola_jefe(BolaJefe bolas[], int max_bolas, Jefe *jefe, Texturas *t,
                     bool base, float vel, int dano, float escala) {
    //Si no hay bolas, no esta el jefe o no hay texturas, retornamos
    if (bolas == NULL || jefe == NULL || t == NULL) return;

    //Vemos que bola es
    Texture2D tex = base ? t->jefe_bola_azul : t->jefe_bola_roja;
    //Calculamos dimensiones
    float w = tex.width * escala;
    float h = tex.height * escala;

    for (int i = 0; i < max_bolas; i++) {
        if (!bolas[i].activo) {
            bolas[i].activo = true;
            bolas[i].base = base; // true = modo base, false = Range Mode
            bolas[i].dano = dano;
            bolas[i].ancho = w;
            bolas[i].alto  = h;

            //La bola parece debajo del jefe, centrada en su ancho
            bolas[i].x = jefe->x + (jefe->ancho - w) * 0.5f;
            bolas[i].y = jefe->y + jefe->alto;

            //Movimiento vertical hacia la nave 
            bolas[i].dx = 0.0f;
            bolas[i].dy = 1.0f;
            bolas[i].velocidad = vel;
            return;
        }
    }
}

void spawn_asteroide(Asteroide *ast, Texturas *t, float x, float y,
                     float dx, float dy, int vida, float escala) {
    //Si no hay asteroides ni texturas retornamos
    if (ast == NULL || t == NULL) return;

    //Iniciamos valores del asteroide
    ast->activo = true;
    ast->vida = vida;
    ast->tamano = 0; // Asteroide grande
    ast->ancho = t->asteroide_grande.width * escala;
    ast->alto  = t->asteroide_grande.height * escala;
    ast->x = x;
    ast->y = y;
    ast->dx = dx;
    ast->dy = dy;
}

//Inicializa y posiciona el agujero negro para la cinematica
void spawn_agujero_negro(AgujeroNegro *ag, Texturas *t, float x, float y, float escala) {
    if (ag == NULL || t == NULL) return;

    ag->activo = true;
    ag->ancho = t->agujero_negro.width * escala;
    ag->alto  = t->agujero_negro.height * escala;
    ag->x = x;
    ag->y = y;
}

void generador(Verde verdes[], Amarillo amarillos[], float ancho_verde,
               float alto_verde, float ancho_amarillo, float alto_amarillo,
               float dt, bool permitir_spawn){
	//Temporizadores
	static float t_verde = 0.0f;
	static float t_amarillo = 0.0f;
	//Variables para saber de que lado salen los enemigos
	static int lado_verde = 1;
	static int lado_amarillo = -1;

	//Si ya no se permite generar más enemigos retornamos
	if(!permitir_spawn) return;
	t_verde += dt;
	t_amarillo += dt;
	//Si ya paso el tiempo para generar un alien verde, lo spawneamos
	if (t_verde >= 0.7f && verdes != NULL) {
		//Recorremos lista de aliens verdes
		for (int i = 0; i < MAX_VERDES; i++) {
			//Si el alien no esta activo o su vida llego a cero
			if (!verdes[i].activo || verdes[i].vida <= 0) {
				t_verde = 0.0f; //Reiniciamos el tiempo de spawn
				//Definimos dimensiones
				verdes[i].ancho = ancho_verde;
				verdes[i].alto = alto_verde;
				//Llamamos la funcion para spawnearlo
				spawn_verde(&verdes[i], lado_verde, 130.0f, alto_verde);
				//Cambiamos el lado a izquierda/derecha
				lado_verde = -lado_verde;
				break;
			}
		}
	}
	//Si ya paso el tiempo para generar el alien amarillo, lo creamos
	if (t_amarillo >= 3.0f && amarillos != NULL) {
		//Recorremos lista de aliens amarillos
		for (int i = 0; i < MAX_AMARILLOS; i++) {
//Si el en ese contenedor el alien no esta activo o el alien no tiene vida
			if (!amarillos[i].activo || amarillos[i].vida <= 0) {
				t_amarillo = 0.0f; //Reiniciamoa el temporizador
				//Asignamos dimensiones
				amarillos[i].ancho = ancho_amarillo;
				amarillos[i].alto = alto_amarillo;
				//Spawneamos alien amarillo
				spawn_amarillo(&amarillos[i], lado_amarillo, 95.0f, 280.0f, 1.5f, 1);
				//Cambiamos el lado que aparecerá el proximo alien
				lado_amarillo = -lado_amarillo; 
				break;
			}
		}
	}
}

//Prepara y coloca al jefe en su posicion inicial con vida completa
void spawn_jefe(Jefe *j, Nave *player){
    if (j == NULL) return;
    inicializar_rostro_jefe(j);
    j->vida = alien_vida;
    j->ataque = 0;
    if (player != NULL && player->alto > 0.0f){
        j->alto = player->alto * 1.0f;
        //Es sobre 2 para que quede más pequeño
        j->ancho = j->alto * (ROSTRO_ANCHO_REF / ROSTRO_ALTO_REF)/2;
    }
    j->x = (W_ANCHO - j->ancho) * 0.5f;
    j->y = 35.0f;
    j->dx = 1.0f;
    j->dy = 0.0f;
    j->t_disparo = 0.0f;
    j->dano_bola = 1;
    j->fase = 0;
    mostrar_mallado_jefe = true;
    detenerRisaJefe(j, NULL, 0);
    actualizarFaseJefe(j);
    usarExpresionRostro(j, ROSTRO_NEUTRO);
}

// --- DIBUJO ---

void dibujar_balas(Bala balas[],Texturas *t){
	//Ciclado para dibujar listas de balas
	for (int i = 0; i < BALAS; i++) {
        if (!balas[i].activo) continue; //Si la bala no esta activa continuamos

//Cargamos la textura correspondiente, viendo si la bala es de la nave o no
        Texture2D textura = balas[i].nave ? t->nave_bala : t->amarillo_bala;

//Indicamos el recorte de la textura, abarcando por completo el dibujo de 
//la bala
		Rectangle recorte_textura = {0.0f, 0.0f, (float)textura.width, 
		(float)textura.height};

//Indica en que posicion se dibujara la bala y con que dimensiones 
		Rectangle destino = {balas[i].x, balas[i].y, balas[i].ancho, 
		balas[i].alto};

//Dibuja la textura de la bala nave/alien tomando en cuenta el dibujo
//del recorte, las coordenadas donde debe aparecer 
        DrawTexturePro(textura, recorte_textura, destino, 
        (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }
}

void dibujar_bolas_jefe(BolaJefe bolas[], int max_bolas, Texturas *t) {
    //Si no hay bolas o texturas retornamos
    if (bolas == NULL || t == NULL) return;

    //Recorrido a la lista de bolas
    for (int i = 0; i < max_bolas; i++) {
        //Si la bola no esta activa continuamos
        if (!bolas[i].activo) continue;
        //Dibujamos la bola dependiendo del tipo
        Texture2D textura = bolas[i].base ? t->jefe_bola_azul : t->jefe_bola_roja;
        if (textura.id <= 0) continue;

        //Calculamos origen y destino de la bola
        Rectangle orig = { 0.0f, 0.0f, (float)textura.width,
        (float)textura.height };

        Rectangle dest = { bolas[i].x, bolas[i].y, bolas[i].ancho,
        bolas[i].alto };
        
        //Dibujamos
        DrawTexturePro(textura, orig, dest, 
        (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }
}

//Dibuja el sprite del agujero negro si esta activo
void dibujar_agujero_negro(AgujeroNegro *agujero, Texturas *t) {
    if (agujero == NULL || t == NULL || !agujero->activo || t->agujero_negro.id <= 0) {
        return;
    }

    Rectangle orig = { 0.0f, 0.0f, (float)t->agujero_negro.width,
                       (float)t->agujero_negro.height };
    Rectangle dest = { agujero->x, agujero->y, agujero->ancho, agujero->alto };
    DrawTexturePro(t->agujero_negro, orig, dest,
                   (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}

//Dibuja el anillo y destellos fisicos del halo alrededor del rostro del jefe
void dibujarHaloFisicoRostro(Jefe *j){
    if (j == NULL || gh == NULL || tri_halo == NULL || num_tri_halo <= 0) return;
    int range_activo = (j->fase >= 3) ? 1 : 0;
    unsigned char r = range_activo ? 255 : 255;
    unsigned char g = range_activo ? 30  : 255;
    unsigned char b = range_activo ? 30  : 255;
    unsigned char a = (j->fase >= 4) ? 255 : 210;

    BeginBlendMode(BLEND_ADDITIVE);
    rlBegin(RL_TRIANGLES);
    rlColor4ub(r, g, b, a);
    for (int t = 0; t < num_tri_halo; t++){
        for (int i = 0; i < 3; i++){
            Nodo *n = &gh->Nodos[tri_halo[3*t + i]];
            rlVertex2f(n->xNew, n->yNew);
        }
    }
    rlEnd();
    EndBlendMode();
}

//Dibuja el resplandor radial aditivo detras del rostro del jefe
void haloRostro(Jefe *j){
    if (j == NULL) return;
    float cx = 0.0f, cy = -0.03f;
    float anch_x = 0.6f, alt_y = 0.65f;
    float hini = 0.8f;
    float hfin = (j->fase >= 4) ? 2.15f : 1.8f;

    int range_activo = (j->fase >= 3) ? 1 : 0;
    unsigned char ri = 255, gi = 255, bi = 255;
    unsigned char re = 255, ge = 255, be = 255;
    unsigned char ai_fan = (j->fase >= 4) ? 245 : 204;
    unsigned char ai_strip = (j->fase >= 4) ? 190 : 128;

    if (range_activo){
        ri = 255; gi = 217; bi = 26;
        re = 255; ge = 102; be = 0;
    }

    BeginBlendMode(BLEND_ADDITIVE);
    rlBegin(RL_TRIANGLES);
    for (int i = 0; i < ROSTRO_SEG_HALO; i++){
        float ang1 = 2.0f * ROSTRO_PI * i / ROSTRO_SEG_HALO;
        float ang2 = 2.0f * ROSTRO_PI * (i + 1) / ROSTRO_SEG_HALO;
        float c1 = cosf(ang1), s1 = sinf(ang1);
        float c2 = cosf(ang2), s2 = sinf(ang2);

        float x1_in = cx + anch_x * hini * c1;
        float y1_in = cy + alt_y * hini * s1;
        float x2_in = cx + anch_x * hini * c2;
        float y2_in = cy + alt_y * hini * s2;

        rlColor4ub(ri, gi, bi, ai_fan);
        rlVertex2f(cx, cy);
        rlVertex2f(x1_in, y1_in);
        rlVertex2f(x2_in, y2_in);

        float x1_out = cx + anch_x * hfin * c1;
        float y1_out = cy + alt_y * hfin * s1;
        float x2_out = cx + anch_x * hfin * c2;
        float y2_out = cy + alt_y * hfin * s2;

        rlColor4ub(ri, gi, bi, ai_strip);
        rlVertex2f(x1_in, y1_in);
        rlVertex2f(x2_in, y2_in);
        rlColor4ub(re, ge, be, 0);
        rlVertex2f(x2_out, y2_out);

        rlColor4ub(ri, gi, bi, ai_strip);
        rlVertex2f(x1_in, y1_in);
        rlColor4ub(re, ge, be, 0);
        rlVertex2f(x2_out, y2_out);
        rlVertex2f(x1_out, y1_out);
    }
    rlEnd();
    EndBlendMode();
}

//Dibuja un brillo exterior difuminado alrededor de un poligono de nodos
void brilloRegionRostro(Jefe *j, int *idx, int n, unsigned char r, unsigned char g, unsigned char b, float grosor){
    Grafo *gr = j->rostro;
    if (gr == NULL || idx == NULL || n <= 0) return;
    float cx = 0.0f, cy = 0.0f;
    for (int i = 0; i < n; i++){
        cx += gr->Nodos[idx[i]].xNew;
        cy += gr->Nodos[idx[i]].yNew;
    }
    cx /= n;
    cy /= n;

    BeginBlendMode(BLEND_ADDITIVE);
    rlBegin(RL_TRIANGLES);
    for (int i = 0; i < n; i++){
        Nodo *cur1 = &gr->Nodos[idx[i]];
        Nodo *cur2 = &gr->Nodos[idx[(i + 1) % n]];

        float dx1 = cur1->xNew - cx, dy1 = cur1->yNew - cy;
        float len1 = sqrtf(dx1 * dx1 + dy1 * dy1);
        if (len1 < 0.0001f) len1 = 0.0001f;

        float dx2 = cur2->xNew - cx, dy2 = cur2->yNew - cy;
        float len2 = sqrtf(dx2 * dx2 + dy2 * dy2);
        if (len2 < 0.0001f) len2 = 0.0001f;

        float o1x = cur1->xNew + (dx1 / len1) * grosor;
        float o1y = cur1->yNew + (dy1 / len1) * grosor;
        float o2x = cur2->xNew + (dx2 / len2) * grosor;
        float o2y = cur2->yNew + (dy2 / len2) * grosor;

        rlColor4ub(r, g, b, 128);
        rlVertex2f(cur1->xNew, cur1->yNew);
        rlVertex2f(cur2->xNew, cur2->yNew);
        rlColor4ub(r, g, b, 0);
        rlVertex2f(o2x, o2y);

        rlColor4ub(r, g, b, 128);
        rlVertex2f(cur1->xNew, cur1->yNew);
        rlColor4ub(r, g, b, 0);
        rlVertex2f(o2x, o2y);
        rlVertex2f(o1x, o1y);
    }
    rlEnd();
    EndBlendMode();
}

//Rellena en abanico una region cerrada del rostro definida por un arreglo de nodos
void dibujarRegionRostro(Jefe *j, int *id, int n, unsigned char r, unsigned char g, unsigned char b, unsigned char a){
    Grafo *gr = j->rostro;
    if (gr == NULL || id == NULL || n <= 0) return;
    float cx = 0.0f, cy = 0.0f;
    for (int i = 0; i < n; i++){
        cx += gr->Nodos[id[i]].xNew;
        cy += gr->Nodos[id[i]].yNew;
    }
    cx /= n;
    cy /= n;

    rlBegin(RL_TRIANGLES);
    rlColor4ub(r, g, b, a);
    for (int i = 0; i < n; i++){
        Nodo *n1 = &gr->Nodos[id[i]];
        Nodo *n2 = &gr->Nodos[id[(i + 1) % n]];
        rlVertex2f(cx, cy);
        rlVertex2f(n1->xNew, n1->yNew);
        rlVertex2f(n2->xNew, n2->yNew);
    }
    rlEnd();
}

//Dibuja ojos, labios y el interior de la boca cuando esta abierta
void ojosYlabiosRostro(Jefe *j){
    if (j == NULL || j->rostro == NULL) return;
    int ojoleft[] = {50,51,52,53,54,55,56,57};
    int ojorigth[] = {61,62,63,64,65,66,67,68};
    int boca[] = {96,97,98,99,100,101,102,103,104,105,106,107};

    int range_activo = (j->fase >= 3) ? 1 : 0;
    unsigned char r = range_activo ? 255 : 135;
    unsigned char g = range_activo ? 13  : 206;
    unsigned char b = range_activo ? 0   : 235;

    brilloRegionRostro(j, ojoleft, 8, r, g, b, 0.03f);
    brilloRegionRostro(j, ojorigth, 8, r, g, b, 0.03f);
    brilloRegionRostro(j, boca, 12, r, g, b, 0.03f);

    dibujarRegionRostro(j, ojoleft, 8, r, g, b, 255);
    dibujarRegionRostro(j, ojorigth, 8, r, g, b, 255);
    dibujarRegionRostro(j, boca, 12, r, g, b, 255);

    if (j->apertura_boca > 0.0f){
        int interior[] = {108,109,110,111,112,113,114,115};
        unsigned char ir = range_activo ? 255 : 237;
        unsigned char ig = range_activo ? 140 : 250;
        unsigned char ib = range_activo ? 13  : 255;
        dibujarRegionRostro(j, interior, 8, ir, ig, ib, 255);
    }
}

//Dibuja las aristas del grafo como mallado sobre el rostro del jefe
void dibujarMalladoRostro(Jefe *j){
    if (j == NULL || j->rostro == NULL || !mostrar_mallado_jefe) return;
    Grafo *g = j->rostro;
    rlBegin(RL_LINES);
    rlColor4ub(40, 45, 60, 175);
    for (int i = 0; i < g->numNodos; i++){
        Arista *act = g->Nodos[i].list_aris;
        while (act != NULL){
            if (i < act->dest){
                Nodo *n1 = &g->Nodos[i];
                Nodo *n2 = &g->Nodos[act->dest];
                rlVertex2f(n1->xNew, n1->yNew);
                rlVertex2f(n2->xNew, n2->yNew);
            }
            act = act->next;
        }
    }
    rlEnd();
}

//Dibuja el halo, malla triangular, mallado de lineas y rasgos del rostro
void dibujarMascaraRostro(Jefe *j){
    Grafo *g = j->rostro;
    if (g == NULL || tri_rostro == NULL || num_tri_rostro <= 0) return;
    haloRostro(j);
    dibujarHaloFisicoRostro(j);

    int range_activo = (j->fase >= 3) ? 1 : 0;
    unsigned char tr = range_activo ? 255 : 255;
    unsigned char tg = range_activo ? 190 : 255;
    unsigned char tb = range_activo ? 20  : 255;

    rlBegin(RL_TRIANGLES);
    rlColor4ub(tr, tg, tb, 255);
    for (int t = 0; t < num_tri_rostro; t++){
        for (int i = 0; i < 3; i++){
            Nodo *n = &g->Nodos[tri_rostro[3*t + i]];
            rlVertex2f(n->xNew, n->yNew);
        }
    }
    rlEnd();

    dibujarMalladoRostro(j);
    ojosYlabiosRostro(j);
}

//Transforma el rostro del jefe a coordenadas de pantalla y lo dibuja
void dibujar_jefe(Jefe *j, Nave *player){
    if (j == NULL || j->rostro == NULL) return;
    if (j->alto <= 0.0f && player != NULL && player->alto > 0.0f){
        j->alto = player->alto * 1.0f;
        j->ancho = j->alto * (ROSTRO_ANCHO_REF / ROSTRO_ALTO_REF)/2;
    }
    float escala = j->alto / ROSTRO_ALTO_REF;
    float cx = j->x + j->ancho * 0.5f;
    float cy = j->y + j->alto * 0.5f;

    rlDisableBackfaceCulling();
    rlPushMatrix();
    rlTranslatef(cx, cy, 0.0f);
    rlScalef(escala, -escala, 1.0f);
    dibujarMascaraRostro(j);
    rlPopMatrix();
    rlDisableBackfaceCulling();
}

// --- PANTALLAS ---

int menu(Nave *player, Texturas *t, Audio *a) {
    int seleccion = 0; // 0 = Cinematica, 1 = Juego directo, 2 = Salir
    char *opciones[3] = {
        "1- INICIAR CINEMATICA E HISTORIA",
        "2- JUGAR PARTIDA DIRECTA",
        "3- SALIR"
    };
    //Si esta cargado el struct de musica
    if (a != NULL) {
    	//Reproducimos musica de fondo en bucle 
        a->musica_fondo.looping = true;
        PlayMusicStream(a->musica_fondo);
    }
    //Ciclo para que permanezca el menu y la musica de fondo
    while (!WindowShouldClose()) {
//La funcion Stream es necesario para que la musica se repita sin cortes
        if (a != NULL) UpdateMusicStream(a->musica_fondo);

        //Navegacion con flechas y teclas W y S
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) 
//Al poner modulo se regresará a la primera opcion una vez que pase la ultima
        	seleccion = (seleccion + 1) % 3;
        if (IsKeyPressed(KEY_UP)   || IsKeyPressed(KEY_W)) 
//Al sumarle 2 emula un tipo retrocedo (Muy padre eso)
        	seleccion = (seleccion + 2) % 3;

        //Tambien por si usa directamente numeros 1, 2 y 3
        if (IsKeyPressed(KEY_ONE))   seleccion = 0;
        if (IsKeyPressed(KEY_TWO))   seleccion = 1;
        if (IsKeyPressed(KEY_THREE)) seleccion = 2;

        //DIBUJADO DE LA PANTALLA
        BeginDrawing(); //Empieza dibujado
        ClearBackground(BLACK); //Limpia y dibuja la pantalla en negro

        // Titulo en rojo con ligera sombra retro (quedo mamalon)
        DrawText("DEAD SPACE", 94, 154, 60, MAROON);
        //Los colores MAROON, RED, RAYWHITE, y YELLOW vienen de Raylib
        DrawText("DEAD SPACE", 90, 150, 60, RED);

        //Dibujamos las 3 opciones en el menú 
        for (int i = 0; i < 3; i++) {
        	//Si el color esta seleccionado lo marcamos 
            Color c = (i == seleccion) ? YELLOW : RAYWHITE;
            DrawText(opciones[i], 110, 350 + i * 70, 24, c);
//DrawText(texto,x,y,tamaño,color) en y lo multiplicamos con i*70
//Para que cada texto aparezca 70 pixeles más abajo
        }
        //Terminamos dibujado
        EndDrawing();
        //Si se selecciona la opcion usando enter
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
//Detenemos la musica de fondo y hacemos la opcion escogida
            if (a != NULL) StopMusicStream(a->musica_fondo);
            return seleccion;
        }
    }
    //Detenemos la musica de fondo por si no se detuvo antes
    if (a != NULL) StopMusicStream(a->musica_fondo);
    return 2;
}

Estadistica *crear_estadisticas(){
	char *tipos[3] = {"Alien Verde", "Alien Amarillo", "Alien Jefe"};
    Estadistica *head = NULL;
    Estadistica *actual = NULL;

    //Ciclo para crear la lista
    for (int i = 0; i < 3; i++) {
        //Asignamos memoria al nuevo nodo
        Estadistica *newNode = (Estadistica*)malloc(sizeof(Estadistica));
        if (newNode == NULL) continue;
        //Copiamos el texto del tipo de alien al nodo
        strncpy(newNode->alien, tipos[i], sizeof(newNode->alien) - 1);
        //Agregamos caracter especial y terminamos de inicializar
        newNode->alien[sizeof(newNode->alien) - 1] = '\0';
        newNode->eliminaciones = 0;
        newNode->next = NULL;
        //Si
        if (head == NULL) {
            head = newNode;
            actual = newNode;
        } else {
            actual->next = newNode;
            actual = newNode;
        }
    }
    return head;
}

void sumar_estadistica(Estadistica *head, char *tipo){
	//Si no esta inicializada la lista retornamos
	if (head == NULL || tipo == NULL) return;
    //Creamos una variable auxiliar
    Estadistica *aux = head;
    //Recorrido para encontrar el nodo que coincida el tipo
    while (aux != NULL) {
        if (strcmp(aux->alien, tipo) == 0) {
//Cuando este coincida, incrementamos el numero de eliminaciones 
            aux->eliminaciones++;
            return;
        }
        //Si no es, vamos al siguiente
        aux = aux->next;
    }
}

void free_estadistica(Estadistica **head){
	//Si la lista ya esta vacia, retornamos
	if (head == NULL) return;
	//Creamos variable auxilia
    Estadistica *aux = *head;
    //Ciclo para movernos en la lista e ir liberando nodos
    while (aux != NULL) {
        Estadistica *sig = aux->next;
        free(aux);
        aux = sig;
    }
    *head = NULL;
}

//Inicia la pila con NULL
Historial *crear_historial() {
    return NULL;
}

void push_historial(Historial **tope, char *nombre) {
    //Si no se inicializo la pila, retornamos
    if (tope == NULL || nombre == NULL) return;
    //Creamos un espacio de memoria
    Historial *newNode = (Historial*)malloc(sizeof(Historial));
    //Si no se pudo crear el espacio de memoria, retornamos
    if (newNode == NULL) return;

    //Pasamos los datos al nodo
    strncpy(newNode->alien, nombre, sizeof(newNode->alien) - 1);
    newNode->alien[sizeof(newNode->alien) - 1] = '\0';
    newNode->next = *tope;
    *tope = newNode;
}


void pop_historial(Historial **tope, char *destino, int tamano) {
    //Si la pila esta vacia, retornamos
    if (tope == NULL || *tope == NULL) return;
    //Creamos variable auxiliar que apunte al tope de la pila
    Historial *temp = *tope;
    //Si el destino es diferente de null y hay tamaño registrado
    if (destino != NULL && tamano > 0) {
    	//Vaciamos los datos del tope
        strncpy(destino, temp->alien, tamano - 1);
        destino[tamano - 1] = '\0';
    }
    //Designamos nuevo tope
    *tope = temp->next;
    free(temp);
}

void free_historial(Historial **tope) {
    //Vemos si la pila ya esta vacia
    if (tope == NULL) return;
    //Si no, vaciamos la pila con puros pop
    while (*tope != NULL) {
        pop_historial(tope, NULL, 0);
    }
}

void registrar_eliminacion(Estadistica *stat, Historial **registro, char *tipo_alien) {
    //Agregamos la eliminacion a la lista de estadisticas y al historial
    sumar_estadistica(stat, tipo_alien);
    push_historial(registro, tipo_alien);
}

void show_estadisticas(Estadistica *stat, Audio *a) {
	//Ciclo para que se muestre la ventana
    while (!WindowShouldClose()) {
        //DIBUJADO DE LA INTERFAZ
        BeginDrawing();
        ClearBackground(BLACK); //Fondo negro

        DrawText("ESTADISTICAS", 110, 110, 42, YELLOW);
        //Variable auxiliar para movernos
        Estadistica *aux = stat;
        int fila = 0;
//Recorrido de la lista enlazada
        while (aux != NULL) {
            char linea[80];
            //Si es el alien Jefe, mostramos si fue eliminado o no
            if (strcmp(aux->alien, "Alien Jefe") == 0) {
//Si lo es pasamos el registro del alien: Alien jefe: 0 (NO ELIMINADO)
//O Alien Jefe: 1 (ELIMINADO)
                snprintf(linea, sizeof(linea), "%s: %d (%s)",
                         aux->alien, aux->eliminaciones,
                         (aux->eliminaciones > 0) ? "ELIMINADO" : "NO ELIMINADO");
//Snprintf: Es el encargado de mostrar lo que hay en los registros            
            } 
            //Si es otro alien, mostramos sus datos normales
            else {
//Pasamos los datos del alien amarillo o verde
//Alien verdde/amarillo eliminados: eliminaciones
                snprintf(linea, sizeof(linea), "%s eliminados: %d",
                         aux->alien, aux->eliminaciones);
            }
//Imprimimos el texto ingresado en el arreglo linea
            DrawText(linea, 80, 240 + fila * 70, 24, RAYWHITE);
//Usamos fila para que cada texto salga con 70 pixeles de distancia 
            fila++; 
//Pasamos al siguiente alien del registro
            aux = aux->next;
        }
//Damos indicaciones al usuario de coko regresar
        DrawText("Presiona ENTER o P para volver", 110, 620, 20, LIGHTGRAY);
        EndDrawing();
//Si se presiona la tecla enter, el espacio o la p se quita la pausa
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
            IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_P)) {
            break;
        }
    }
}

void show_historial(Historial *tope, Audio *a){
	//Ciclo para mostrar la interfaz del historial
    while (!WindowShouldClose()) {
        //DIBUJADO DE LA INTERFAZ
        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("HISTORIAL DE BAJAS", 95, 90, 38, YELLOW);
//Si el top esta vacio (Osea, si no se ha eliminado un enemigo)
        if (tope == NULL) {
            DrawText("Aun no hay enemigos eliminados.", 110, 260, 22, RAYWHITE);
        } else {
        	//Variable auxiliar para movernos
            Historial *aux = tope;
            int indice = 1; //Numero de renglon en el que estamos
            int max_visibles = 10; //Ponemos un limite para que no se desborde
//Ciclo de dibujado del texto hasta el limite o llegar a los 10 elementos
            while (aux != NULL && indice <= max_visibles) {
                char linea[80];
//Armamos el texto a mostrar en el arreglo (alien, tipo de alien)
                snprintf(linea, sizeof(linea), "%d. %s", indice, aux->alien);
                Color c = RAYWHITE;
//Escribimos el texto de la linea con una distancia de 38 pixeles de la anterior
                DrawText(linea, 110, 210 + (indice - 1) * 38, 22, c);
//Pasamos a la siguiente linea a escribir e incrementamos el indice
                aux = aux->next;
                indice++;
            }
            //Si la lista no llego a su limite y aún hay más aliens
            if (aux != NULL) {
                DrawText("... hay mas registros anteriores en la pila.",
                         110, 210 + max_visibles * 38 + 10, 18, LIGHTGRAY);
            }
        }

        DrawText("Presiona ENTER o P para volver", 110, 650, 20, LIGHTGRAY);
        EndDrawing();
    //Si presiona enter, espacio o la letras P salimos del historial
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
            IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_P)) {
            break;
        }
    }
}

int pausa(Audio *a, Estadistica *stats, Historial *registro) {
//Opciones a elegir
//0: Reanudar, 1: Estadisticas, 2: Historial, 3: Abandonar    
    int seleccion = 0; 
    char *opciones[4] = {
        "-REANUDAR PARTIDA",
        "-VER ESTADISTICAS",
        "-VER HISTORIAL",
        "-ABANDONAR LA PARTIDA"
    };

    //Pausamos la musica de combate al entrar al menu de pausa
    if (a != NULL) PauseMusicStream(a->musica_combate);
    //Ciclo de la interfaz
    while (!WindowShouldClose()) {
        //Navegacion circular entre las 4 opciones con flechas y/o W/S
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            seleccion = (seleccion + 1) % 4;
        }
        //Aplicamos lo mismo que con el menu para simular el retroceso
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            seleccion = (seleccion + 3) % 4;
        }

        // Atajos directos con teclas 1 a 4
        if (IsKeyPressed(KEY_ONE))   seleccion = 0;
        if (IsKeyPressed(KEY_TWO))   seleccion = 1;
        if (IsKeyPressed(KEY_THREE)) seleccion = 2;
        if (IsKeyPressed(KEY_FOUR))  seleccion = 3;

        //Confirmar seleccion con Enter 
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            //Si se escogio la opcion de raunudar partida
            if (seleccion == 0) {
                // Reanuda la musica de combate y regresa al juego
                if (a != NULL) ResumeMusicStream(a->musica_combate);
                return 1;
            }
            //Si se escogio la opción de ver estadisticas 
            else if (seleccion == 1) {
                //Abre la vista de la lista de estadisticas
                show_estadisticas(stats, a);
            } 
            //Si se escogio la opcion de ver el historial
            else if (seleccion == 2) {
                // Abre la vista de la pila del historial
                show_historial(registro, a);
            } 
            //Si se escogio la opcion de abandonar la partida
            else if (seleccion == 3) {
//Detiene la musica de combate e indica abandonar la partida
                if (a != NULL) StopMusicStream(a->musica_combate);
                return 0;
            }
        }
        //DIBUJADO DE LA INTERFAZ
        BeginDrawing();
        ClearBackground(BLACK); //Fondo negro

        DrawText("PAUSA", 215, 130, 52, BLUE);
        //Ciclo para mostrar las opciones 
        for (int i = 0; i < 4; i++) {
        	//Con esto marcamos con amarillo la opcion en la que estamos
            Color c = (i == seleccion) ? YELLOW : RAYWHITE;
            //Escribimos el texto con una separacion de 65 pixeles
            DrawText(opciones[i], 110, 270 + i * 65, 24, c);
        }
        //Especificamos opciones a nuestro redondo usuario ^^
        DrawText("Flechas / W-S para mover, ENTER para elegir", 85, 620, 20, LIGHTGRAY);

        EndDrawing();
    }

    //Si se cerro la ventana mientras estaba en pausa, detiene la musica y sale
    if (a != NULL) StopMusicStream(a->musica_combate);
    return 0;
}

int game_over(Audio *a, Estadistica *stats, Historial *registro){
// 0: Reintentar, 1: Estadisticas, 2: Historial, 3: Volver al menu
	int seleccion = 0; 
    char *opciones[4] = {
        "-REINTENTAR",
        "-VER ESTADISTICAS DE LA PARTIDA",
        "-VER HISTORIAL DE ENEMIGOS DERROTADOS",
        "-VOLVER AL MENU"
    };

    //Detiene la musica de combate o del jefe al entrar en Game Over
    if (a != NULL){
        StopMusicStream(a->musica_combate);
        StopMusicStream(a->musica_jefe);
    }
    //Ciclo de la interfaz
    while (!WindowShouldClose()) {
    	//Lo movimientos de las opciones
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            seleccion = (seleccion + 1) % 4;
        }
        //Lo mismo que con pausa y el menú
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            seleccion = (seleccion + 3) % 4;
        }
        //Opcion alternativa al tocar las teclas de numeros
        if (IsKeyPressed(KEY_ONE))   seleccion = 0;
        if (IsKeyPressed(KEY_TWO))   seleccion = 1;
        if (IsKeyPressed(KEY_THREE)) seleccion = 2;
        if (IsKeyPressed(KEY_FOUR))  seleccion = 3;
		
		//Si se presiona enter para escoger la opción         
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            //Si se escogio reintentar la partida
            if (seleccion == 0) {
                return 1; // Reintentar partida
            } 
            //Si se escogio ver la estadisticas
            else if (seleccion == 1) {
                show_estadisticas(stats, a);
            } 
            //Si se escogió ver el historial de aliens eliminados
            else if (seleccion == 2) {
                show_historial(registro, a);
            } 
            //Si se escogió volver al menú
            else if (seleccion == 3) {
                return 0; // Volver al menu
            }
        }
        //DIBUJADO DE LA INTERFAZ
        BeginDrawing();
        ClearBackground(BLACK); //Fondo negro

        DrawText("GAME OVER", 145, 130, 52, RED);
        //Impresion de texto
        for (int i = 0; i < 4; i++) {
        //Si la opcion esta seleccionada la resaltamos con amarillo
            Color c = (i == seleccion) ? YELLOW : RAYWHITE;
        //Dibuja la opcion con un intervalo de 65 pixeles cada una    
            DrawText(opciones[i], 70, 270 + i * 65, 22, c);
        }
        //Damos indicaciones a nuestro usuario
        DrawText("Flechas / W-S para mover, ENTER para elegir", 85, 620, 20, LIGHTGRAY);

        EndDrawing();
    }

    return 0;
}

// --- FLUJO ---

int pelea_aliens(Nave *player, Texturas *t, Audio *a,
                  Estadistica *stats, Historial **registro) {
    //Si el jugador o las texturas no han sido cargadas, regresamos
    if (player == NULL || t == NULL) return 0;

// Inicializamos estado, posicion y animaciones de la nave para la pelea
    player->vida = 5;
    player->movimiento = 300.0f;
    player->x = (W_ANCHO - player->ancho) * 0.5f;
    player->y = W_ALTO - player->alto - 20.0f;

    //Variables globales relacionadas a la nave
    escudo = false;
    disparo = false;
    sprite_lose = 0;
    t_lose = 0.0f;
    lose_end = false;

    // Contenedores locales de enemigos y balas
    Verde verdes[MAX_VERDES] = {0};
    Amarillo amarillos[MAX_AMARILLOS] = {0};
    Bala balas[BALAS] = {0};
    BolaJefe bolas_jefe[MAX_BOLAS_JEFE] = {0};

    //Dimensiones de los aliens
    float ancho_verde = t->verde_1.width * 0.08f;
    float alto_verde = t->verde_1.height * 0.08f;
    float ancho_amarillo = t->amarillo_1.width * 0.08f;
    float alto_amarillo = t->amarillo_1.height * 0.08f;

    //Duracion exacta de la pelea segun la musica de combate
    float duracion_combate = 0.0f;
    if (a != NULL) {
    	//La musica se deja de reproducir una vez que se acabe
        a->musica_combate.looping = false; 
        //Reproducimos la musica y medimos la duración de esta
        PlayMusicStream(a->musica_combate);
        duracion_combate = GetMusicTimeLength(a->musica_combate);
    }
    //Cronometro del tiempo de combate
    float t_combate = 0.0f;
    float t_derrota = 0.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

 //Si se pausa la partida, detiene y reanuda la musica de combate
        if (IsKeyPressed(KEY_P) && player->vida > 0) {
        //Si el usuario decidio abandonar la partida
            if (!pausa(a, stats, *registro)) {
                return 0; //Abandonamos la partida
            }
            continue; //Evitamos sumar un salto grande de dt al volver de pausa
        }

        //Actualiza el flujo de audio de combate
        if (a != NULL) {
            UpdateMusicStream(a->musica_combate);
        }

        //Asignamos al cronometro el tiempo transcurrido
        t_combate += dt;

        //Detiene el generador cuando falten 15 segundos o menos para acabar la cancion
//Definimos la llave que activa y desactiva el generador a aliens
        bool permitir_spawn = true;
        //Codicional 
        if (duracion_combate > 0.0f) {
        //Definimos el tiempo que falta para que el combate termine
            float tiempo_restante = duracion_combate - t_combate;
//Si el tiempo de combate es menor o igual a 15 segundos
            if (tiempo_restante <= 15.0f) {
                permitir_spawn = false;//Detenemos el generador
            }
//Cuando el tiempo de combate supere la duración de este, nos salimos
            if (t_combate >= duracion_combate) {
                break;
            }
        }

        //Generacion de enemigos verdes y amarillos
        generador(verdes, amarillos, ancho_verde, alto_verde,
                  ancho_amarillo, alto_amarillo, dt, permitir_spawn);

        //Movimiento, escudo, disparo y balas
        mover_nave(player, dt);
        usar_escudo(player, dt);
        disparo_doble(player, balas, t, a, dt);
        mover_balas(balas, dt);
        mover_bolas_jefe(bolas_jefe, MAX_BOLAS_JEFE, dt);

        //Lista de aliens verdes y aplicacion de su movimiento
        for (int i = 0; i < MAX_VERDES; i++) {
            mover_verde(&verdes[i], player, 1, dt);
        }
        //Lista de aliens amarillos y aplicación de su movimiento
        for (int i = 0; i < MAX_AMARILLOS; i++) {
            mover_amarillo(&amarillos[i], balas, t, dt);
        }

        //Colisiones entre balas, enemigos y nave
        colisiones(player, verdes, amarillos, balas, bolas_jefe, NULL, 0, NULL, a, stats, registro);

		//Si la vida de la nave llega a 0
        if (player->vida <= 0) {
        	//Detenmos la musica
            if (a != NULL) StopMusicStream(a->musica_combate);
            t_derrota += dt;
            if (t_derrota >= 3.0f) return 0;
        }

        // DIBUJADO DE ESCENA Y HUD
        BeginDrawing();
        ClearBackground(BLACK);

//Ponemos el fondo del espacio con estrellas rojas
        if (t->fondo_rojo.id > 0) {
            Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_rojo.width,
                                    (float)t->fondo_rojo.height };
            Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
            DrawTexturePro(t->fondo_rojo, src_fondo, dst_fondo,
                           (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
        }

        //Listado de aliens verdes
        for (int i = 0; i < MAX_VERDES; i++) {
            if (verdes[i].activo && verdes[i].vida > 0) {
                //Obtenemos el sprite del alien verde
                Texture2D sprite_v = animar_verde(t, dt);
                //Sacamos su hitox 
                Rectangle orig_v = { 0.0f, 0.0f, (float)sprite_v.width,
                 (float)sprite_v.height };

                Rectangle dest_v = { verdes[i].x, verdes[i].y, 
                verdes[i].ancho, verdes[i].alto };
                //Lo dibujamos
                DrawTexturePro(sprite_v, orig_v, dest_v, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
            }
        }
        //Listado de aliens amarillos
        for (int i = 0; i < MAX_AMARILLOS; i++){
            if (amarillos[i].activo && amarillos[i].vida > 0) {
            	//Obtenemos el sprite del alien amarillo
                Texture2D sprite_a = animar_amarillo(t, dt);
                //Calculamos su hitbox
                Rectangle orig_a = { 0.0f, 0.0f, (float)sprite_a.width,
                 (float)sprite_a.height };

                Rectangle dest_a = { amarillos[i].x, amarillos[i].y,
                amarillos[i].ancho, amarillos[i].alto };
                //Lo animamos
                DrawTexturePro(sprite_a, orig_a, dest_a, 
                (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
            }
        }
        //Dibujamos las balas
        dibujar_balas(balas, t);
        dibujar_bolas_jefe(bolas_jefe, MAX_BOLAS_JEFE, t);
        //Obtenemos el sprite de la nave
        Texture2D sprite_nave = animar_nave(t, player, dt);
        if (sprite_nave.id > 0) {
        	//Definimos su hitbox
            Rectangle orig_n = { 0.0f, 0.0f, (float)sprite_nave.width,
            (float)sprite_nave.height };
            
            Rectangle dest_n = {player->x, player->y, player->ancho,
            player->alto};
            //Dibujamos la nave
            DrawTexturePro(sprite_nave, orig_n, dest_n, 
            (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        }
        //Si el escudo es activado 
        if (escudo && player->vida > 0) {
        	//Dibujamos el circulo que representa en el sprite
            DrawCircleLines((int)(player->x + player->ancho * 0.5f),
                            (int)(player->y + player->alto * 0.5f),
                            RADIO, SKYBLUE);
        }

        //INDICADORES DE LA PANTALLA

        //Pone el indicador de vida arriba a la izquierda
        DrawText("VIDA:", 15, 12, 18, RAYWHITE);
        //Dibuja contorno blanco de la barra
        DrawRectangleLines(72, 12, 124, 18, RAYWHITE);
        //Variable que medira el ancho de la barra de vida
        int ancho_vida = (player->vida > 0) ? (player->vida * 120) / 5 : 0;
        //Dibuja la barra de vida roja respecto a la vida de la nave
        DrawRectangle(74, 14, ancho_vida, 14, RED);
        //Dibujamos los datos del escudo
        DrawText(escudo ? "ESCUDO: ACTIVO" : "ESCUDO [E]", 15, 36, 16, SKYBLUE);
        //Dibujamos el texto que indica como pausar
        DrawText("[P] PAUSA", W_ANCHO - 115, 14, 18, YELLOW);

        EndDrawing();
    }
    //Por si la ventana se cierra, pausamos la musica
    if (a != NULL) StopMusicStream(a->musica_combate);
    return player->vida > 0;
}

//Ejecuta la pelea completa contra el jefe y maneja victoria, derrota y pausa
void pelea_jefe(Nave *player, Jefe *jefe, Texturas *t, Audio *a,
                Estadistica *stats, Historial **registro){
    if (player == NULL || jefe == NULL || t == NULL) return;

    player->vida = 5;
    player->movimiento = 300.0f;
    player->x = (W_ANCHO - player->ancho) * 0.5f;
    player->y = W_ALTO - player->alto - 20.0f;

    escudo = false;
    disparo = false;
    sprite_lose = 0;
    t_lose = 0.0f;
    lose_end = false;

    spawn_jefe(jefe, player);

    Bala balas[BALAS] = {0};
    BolaJefe bolas_jefe[MAX_BOLAS_JEFE] = {0};

    if (a != NULL){
        a->musica_jefe.looping = true;
        PlayMusicStream(a->musica_jefe);
    }

    bool risa_disparada = false;
    float t_post_risa = 0.0f;

    while (!WindowShouldClose()){
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_P) && player->vida > 0){
            if (a != NULL) PauseMusicStream(a->musica_jefe);
            int sel = 0;
            char *ops[4] = {
                "-REANUDAR PARTIDA",
                "-VER ESTADISTICAS",
                "-VER HISTORIAL",
                "-ABANDONAR LA PARTIDA"
            };
            bool abandonar = false;
            while (!WindowShouldClose()){
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) sel = (sel + 1) % 4;
                if (IsKeyPressed(KEY_UP)   || IsKeyPressed(KEY_W)) sel = (sel + 3) % 4;
                if (IsKeyPressed(KEY_ONE))   sel = 0;
                if (IsKeyPressed(KEY_TWO))   sel = 1;
                if (IsKeyPressed(KEY_THREE)) sel = 2;
                if (IsKeyPressed(KEY_FOUR))  sel = 3;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)){
                    if (sel == 0){
                        if (a != NULL) ResumeMusicStream(a->musica_jefe);
                        break;
                    } else if (sel == 1){
                        show_estadisticas(stats, a);
                    } else if (sel == 2){
                        show_historial(*registro, a);
                    } else if (sel == 3){
                        abandonar = true;
                        break;
                    }
                }
                BeginDrawing();
                ClearBackground(BLACK);
                DrawText("PAUSA", 215, 130, 52, BLUE);
                for (int i = 0; i < 4; i++){
                    Color c = (i == sel) ? YELLOW : RAYWHITE;
                    DrawText(ops[i], 110, 270 + i * 65, 24, c);
                }
                DrawText("Flechas / W-S para mover, ENTER para elegir", 85, 620, 20, LIGHTGRAY);
                EndDrawing();
            }
            if (abandonar){
                detenerRisaJefe(jefe, a, 0);
                if (a != NULL) StopMusicStream(a->musica_jefe);
                player->vida = 1;
                return;
            }
            continue;
        }

        if (a != NULL){
            UpdateMusicStream(a->musica_jefe);
        }

        if (player->vida > 0 && jefe->vida > 0){
            actualizarFaseJefe(jefe);
            mover_nave(player, dt);
            usar_escudo(player, dt);
            disparo_doble(player, balas, t, a, dt);
            mover_balas(balas, dt);
            mover_jefe(jefe, dt);

            jefe->t_disparo += dt;
            if (jefe->t_disparo >= jefe->intervalo_disparo){
                jefe->t_disparo = 0.0f;
                bool es_base = (jefe->fase < 3) ? true : false;
                float escala_bola = es_base ? 0.05f : 0.06f;
                spawn_bola_jefe(bolas_jefe, MAX_BOLAS_JEFE, jefe, t,
                                es_base, jefe->vel_bola, jefe->dano_bola, escala_bola);
            }

            mover_bolas_jefe(bolas_jefe, MAX_BOLAS_JEFE, dt);
            colisiones(player, NULL, NULL, balas, bolas_jefe, NULL, 0, jefe, a, stats, registro);
        } else if (player->vida > 0){
            mover_nave(player, dt);
            usar_escudo(player, dt);
            disparo_doble(player, balas, t, a, dt);
            mover_balas(balas, dt);
            mover_bolas_jefe(bolas_jefe, MAX_BOLAS_JEFE, dt);
        }

        if (jefe->vida <= 0 && player->vida > 0){
            detenerRisaJefe(jefe, a, 0);
            if (a != NULL) StopMusicStream(a->musica_jefe);
            break;
        }

        if (player->vida <= 0){
            if (a != NULL) StopMusicStream(a->musica_jefe);
            if (!risa_disparada){
                risa_disparada = true;
                iniciarRisaJefe(jefe, a);
            }
            actualizarRisaJefe(jefe, a, dt);
            if (!jefe->riendo){
                t_post_risa += dt;
                if (t_post_risa >= 1.0f){
                    break;
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (t->fondo_rojo.id > 0){
            Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_rojo.width,
                                    (float)t->fondo_rojo.height };
            Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
            DrawTexturePro(t->fondo_rojo, src_fondo, dst_fondo,
                           (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
        }

        dibujar_jefe(jefe, player);
        dibujar_balas(balas, t);
        dibujar_bolas_jefe(bolas_jefe, MAX_BOLAS_JEFE, t);

        Texture2D sprite_nave = animar_nave(t, player, dt);
        if (sprite_nave.id > 0){
            Rectangle orig_n = { 0.0f, 0.0f, (float)sprite_nave.width,
                               (float)sprite_nave.height };
            Rectangle dest_n = { player->x, player->y, player->ancho, player->alto };
            DrawTexturePro(sprite_nave, orig_n, dest_n,
                           (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
        }

        if (escudo && player->vida > 0){
            DrawCircleLines((int)(player->x + player->ancho * 0.5f),
                            (int)(player->y + player->alto * 0.5f),
                            RADIO, SKYBLUE);
        }

        DrawText("VIDA:", 15, 12, 18, RAYWHITE);
        DrawRectangleLines(72, 12, 124, 18, RAYWHITE);
        int ancho_vida = (player->vida > 0) ? (player->vida * 120) / 5 : 0;
        DrawRectangle(74, 14, ancho_vida, 14, RED);

        DrawText("JEFE:", 15, 62, 18, RAYWHITE);
        DrawRectangleLines(72, 62, 204, 18, RAYWHITE);
        int ancho_jefe = (jefe->vida > 0) ? (jefe->vida * 200) / 100 : 0;
        DrawRectangle(74, 64, ancho_jefe, 14, ORANGE);

        DrawText(escudo ? "ESCUDO: ACTIVO" : "ESCUDO [E]", 15, 36, 16, SKYBLUE);
        DrawText("[P] PAUSA", W_ANCHO - 115, 14, 18, YELLOW);

        EndDrawing();
    }

    detenerRisaJefe(jefe, a, 0);
    if (a != NULL) StopMusicStream(a->musica_jefe);
}

void start_game(Nave *player, Jefe *jefe, Texturas *t, Audio *a){
	//Si no hay nave, no hay texturas, o no hay audio, retornamos 
	if (player == NULL || t == NULL || a == NULL) return;
	//Definimos el estado por defecto del juego en el Menu
    EstadoJuego estado = MENU;

    bool modo_historia = false;
    //Bandera para saber si la derrota ocurrio en la pelea contra el jefe
    bool reintentar_en_jefe = false;
    //Creamos la lista de estadisticas, y la pila del historial
    Estadistica *stats = crear_estadisticas();
    Historial *historial = crear_historial();
    AgujeroNegro agujero_cinematica = {0};
    //Ciclo del juego que termina cuando se escoja la opcion salir
    while (!WindowShouldClose() && estado != SALIR) {
        //Si el estado es el menú
        switch (estado) {
            case MENU: {
                //Reiniciamos registros al volver al menu principal
                free_estadistica(&stats);
                free_historial(&historial);
                stats = crear_estadisticas();
                historial = crear_historial();
                omitir_cinematica_1 = false;
                saltar_cinematica_1 = false;
                reintentar_en_jefe = false;
                //Capturamos la opción que el jugador escoja en el menú
                // 0 = Cinematica, 1 = Directo, 2 = Salir
                int op = menu(player, t, a); 
                //Si se escogio la historia iniciamos la cinematica 1
                if (op == 0) {
                    modo_historia = true;
                    estado = CINEMATICA_1;
                } 
        //Si se escogio la pelea directa vamos a la pelea de aliens
                else if (op == 1) {
                    modo_historia = false;
                    estado = PELEA_ALIENS;
                } 
                //Si se escogío salir, terminamos el programa
                else {
                    estado = SALIR;
                }
                break;
            }
            //Si estamos en el estado de cinematica
            case CINEMATICA_1: {
            	//Muestra cinematica 1
                if (!omitir_cinematica_1) {
                    omitir_cinematica = false;
                    cinematica_1(player, &agujero_cinematica, t, a);
                }
//Cambiamos el estado cuando termine la cinematoca para la pelea de aliens
                estado = PELEA_ALIENS;
                break;
            }
            //Si estamos en el estado de pelea de aliens
            case PELEA_ALIENS: {
//Resultados posibles: 1 = sobrevivio a la pelea, 0 = perdio o abandono 
                int resultado = pelea_aliens(player, t, a, stats, &historial);
//Si la vida del jugador llego a 0 pasamos a la interfaz de game over
                if (player->vida <= 0) {
                    reintentar_en_jefe = false;
                    estado = GAME_OVER;
                } 
//Si el usuario decidio abandonar la partida pasamos al estao de menu
                else if (resultado == 0) {
                    estado = MENU;
                } 
//Si el usuario gano la ronda vemos si aceptó cinematicas
//Si las acepto, mostramos cinematica del jefe, si no, va la pelea directa
                else {
                    estado = modo_historia ? CINEMATICA_2 : PELEA_JEFE;
                }
                break;
            }
            //Si el estado esta en la cinematica del jefe
            case CINEMATICA_2: {
            	//Corremos cinematica
                omitir_cinematica = false;
                cinematica_2(player, jefe, t, a);
                //Cambiamos el estado a pelea del jefe
                estado = PELEA_JEFE;
                break;
            }
            //Si estamos en el estado de la pelea del jefe
            case PELEA_JEFE: {
            	//Corremos la pelea del jefe
                pelea_jefe(player, jefe, t, a, stats, &historial);
//Si al terminar la vida del jugador llego a cero, mostramos interfaz
//De Game Over y marcamos que reintente directo en el jefe
                if (player->vida <= 0) {
                    reintentar_en_jefe = true;
                    estado = GAME_OVER;
                } 
//Si el jugador ganó, mostramos cinematica o vamos directamente al menú
                else {
                    reintentar_en_jefe = false;
                    estado = modo_historia ? CINEMATICA_3 : MENU;
                }
                break;
            }
            //Si estamos en el estado de la cinematica 3
            case CINEMATICA_3: {
            	//Corremos la ultima cinematica
                omitir_cinematica = false;
                cinematica_3(player, jefe, t, a);
                //Cambiamos al estado de menu al terminar la cinematica 3
                estado = MENU;
                break;
            }
            //Si estamos en el estado de Game Over
            case GAME_OVER: {
            	//Mandamoz a la interfaz de game over
                int reintentar = game_over(a, stats, historial);
                //Si el usuario quiere reintentar
                if (reintentar) {
//Reiniciamos estadisticas e historial y vamos a la etapa donde perdimos
                    free_estadistica(&stats);
                    free_historial(&historial);
                    stats = crear_estadisticas();
                    historial = crear_historial();
                    omitir_cinematica_1 = true;
                    estado = reintentar_en_jefe ? PELEA_JEFE : PELEA_ALIENS;
                }
                //Si decio ir al menu, cambiamos al estado del menú
                else {
                    reintentar_en_jefe = false;
                    estado = MENU;
                }
                break;
            }
            //Al salir nos vamos a casa
            case SALIR:
            default:
                break;
        }
    }
    //DATO PARA REPASO:
    //Liberamos las estructuras dinamicas de la partida al salir de start_game;
    // las texturas y el audio siguen liberandose en main con liberar_texturas y liberar_audio.
    free_estadistica(&stats);
    free_historial(&historial);
}

void cinematica_1(Nave *player, AgujeroNegro *agujero, Texturas *t, Audio *a){
	//Si no hay jugador o texturas retornamos
	if (player == NULL || t == NULL) return;
	//Si se salta o se omite la cinematica 1 retornamos
	if (saltar_cinematica_1 || omitir_cinematica_1 || omitir_cinematica) return;

	//Tiempos de duracion de cada etapa para completar 60 segundos exactos
	const float duracion_total = 60.0f;
	const float duracion_asteroides = 34.0f;
	const float duracion_caida_agujero = 10.0f;
	const float duracion_pantalla_negra = 5.0f;
	const float duracion_fase_roja = 11.0f;

	//Definimos los atributos y posicion inicial de la nave
	player->vida = 5;
	player->movimiento = 320.0f;
	player->x = (W_ANCHO - player->ancho) * 0.5f;
	player->y = W_ALTO - player->alto - 40.0f;

	//Arreglos locales para los asteroides y las balas de la cinematica
	Asteroide asteroides[MAX_ASTEROIDES_CINEMATICA] = {0};
	Bala balas[BALAS] = {0};
	float escala_ast = 0.12f;
	float w_ast = t->asteroide_grande.width * escala_ast;

	//Coordenadas en X donde apareceran los asteroides
	float coords_x[MAX_ASTEROIDES_CINEMATICA] = {
		W_ANCHO * 0.18f - w_ast * 0.5f,
		W_ANCHO * 0.36f - w_ast * 0.5f,
		W_ANCHO * 0.50f - w_ast * 0.5f,
		W_ANCHO * 0.64f - w_ast * 0.5f,
		W_ANCHO * 0.82f - w_ast * 0.5f,
		W_ANCHO * 0.50f - w_ast * 0.5f
	};
	//Coordenadas en Y donde apareceran los asteroides
	float coords_y[MAX_ASTEROIDES_CINEMATICA] = {
		150.0f,
		220.0f,
		110.0f,
		220.0f,
		150.0f,
		260.0f
	};

	//Spawneamos todos los asteroides de la cinematica
	for (int i = 0; i < MAX_ASTEROIDES_CINEMATICA; i++) {
		spawn_asteroide(&asteroides[i], t, coords_x[i], coords_y[i], 0.0f, 0.0f, 2, escala_ast);
	}

	//Preparamos el agujero negro en el centro y lo mantenemos inactivo al inicio
	AgujeroNegro agujero_local = {0};
	AgujeroNegro *ag = (agujero != NULL) ? agujero : &agujero_local;
	float escala_ag = 0.25f;
	spawn_agujero_negro(ag, t,
	                    (W_ANCHO - t->agujero_negro.width * escala_ag) * 0.5f,
	                    (W_ALTO - t->agujero_negro.height * escala_ag) * 0.5f,
	                    escala_ag);
	ag->activo = false;

	//Si esta cargado el audio, reproducimos la musica de fondo en bucle
	if (a != NULL) {
		a->musica_fondo.looping = true;
		PlayMusicStream(a->musica_fondo);
	}

	//Cronometros y banderas de control para las etapas de la cinematica
	float t_global = 0.0f;
	float t_disparo_auto = 0.0f;
	float t_flash_auto = 0.0f;
	int indice_objetivo = 0;
	bool fase_agujero_iniciada = false;
	bool fase_negro_iniciada = false;
	bool fase_rojo_iniciada = false;
	float t_negro = 0.0f;
	float t_rojo = 0.0f;

	//Ciclo principal de la cinematica 1
	while (!WindowShouldClose()) {
		//Obtenemos el tiempo transcurrido desde el ultimo frame
		float dt = GetFrameTime();

		//Si se presiona espacio, escape o tab, marcamos para saltar y salimos
		if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_TAB)) {
			saltar_cinematica_1 = true;
			break;
		}
		//Verificamos si se pidio saltar u omitir la cinematica
		if (saltar_cinematica_1 || omitir_cinematica_1 || omitir_cinematica) {
			break;
		}

		//Actualizamos el stream de musica de fondo
		if (a != NULL) {
			UpdateMusicStream(a->musica_fondo);
		}

		//Acumulamos el tiempo global sin pasar del minuto exacto
		t_global += dt;
		if (t_global > duracion_total) {
			t_global = duracion_total;
		}

		//Apagamos el efecto de disparo cuando termina el tiempo del destello
		if (t_flash_auto > 0.0f && (t_flash_auto -= dt) <= 0.0f) {
			disparo = false;
		}

		//Etapa 1: la nave avanza sola y dispara a los meteoritos
		if (t_global < duracion_asteroides) {
			//Avanzamos el indice hasta encontrar el siguiente asteroide activo y con vida
			while (indice_objetivo < MAX_ASTEROIDES_CINEMATICA &&
			       (!asteroides[indice_objetivo].activo || asteroides[indice_objetivo].vida <= 0)) {
				indice_objetivo++;
			}

			//Calculamos la posicion horizontal objetivo para alinear la nave con el asteroide
			float objetivo_x = player->x;
			bool tiene_objetivo = false;
			if (indice_objetivo < MAX_ASTEROIDES_CINEMATICA) {
				objetivo_x = asteroides[indice_objetivo].x + asteroides[indice_objetivo].ancho * 0.5f - player->ancho * 0.5f;
				tiene_objetivo = true;
			}

			//Movemos la nave automaticamente hacia el objetivo respetando limites de pantalla
			float diff_x = objetivo_x - player->x;
			float paso_max = player->movimiento * dt;
			if (fabsf(diff_x) <= paso_max) {
				player->x = objetivo_x;
				player->dx = 0.0f;
			} else if (diff_x > 0.0f) {
				player->dx = 1.0f;
				player->x += paso_max;
			} else {
				player->dx = -1.0f;
				player->x -= paso_max;
			}

			if (player->x < 0.0f) player->x = 0.0f;
			if (player->x + player->ancho > W_ANCHO) player->x = W_ANCHO - player->ancho;

			//Disparamos automaticamente cuando la nave esta alineada y cumple la cadencia
			t_disparo_auto += dt;
			if (tiene_objetivo && fabsf(diff_x) <= player->ancho * 0.65f && t_disparo_auto >= cadencia_nave) {
				t_disparo_auto = 0.0f;
				float w = t->nave_bala.width * 0.06f;
				float h = t->nave_bala.height * 0.06f;
				float y = player->y + player->alto * 0.25f - h;
				//Creamos las dos balas desde las alas de la nave
				crear_bala(balas, player->x + player->ancho * 0.12f - w * 0.5f, y, -1.0f, 600.0f, w, h);
				crear_bala(balas, player->x + player->ancho * 0.88f - w * 0.5f, y, -1.0f, 600.0f, w, h);
				disparo = true;
				t_flash_auto = 0.10f;
				if (a != NULL) PlaySound(a->nave_disparo);
			}

			//Movemos balas y revisamos colisiones con los asteroides
			mover_balas(balas, dt);
			colisiones(player, NULL, NULL, balas, NULL, asteroides, MAX_ASTEROIDES_CINEMATICA, NULL, a, NULL, NULL);

			//Verificamos si aun quedan asteroides vivos
			bool quedan_asteroides = false;
			for (int i = 0; i < MAX_ASTEROIDES_CINEMATICA; i++) {
				if (asteroides[i].activo && asteroides[i].vida > 0) {
					quedan_asteroides = true;
					break;
				}
			}
			//Si ya no quedan asteroides, avanzamos directo a la siguiente etapa
			if (!quedan_asteroides) {
				t_global = duracion_asteroides;
			}
		}
		//Etapa 2: aparicion del agujero negro y absorcion progresiva de la nave
		else if (t_global < duracion_asteroides + duracion_caida_agujero) {
			disparo = false;
			//Activamos y centramos el agujero negro al entrar a esta etapa
			if (!fase_agujero_iniciada) {
				fase_agujero_iniciada = true;
				ag->activo = true;
				ag->x = (W_ANCHO - ag->ancho) * 0.5f;
				ag->y = (W_ALTO - ag->alto) * 0.5f;
			}
			//Atraemos la nave hacia el centro del agujero negro y reducimos su tamano
			float centro_x = ag->x + ag->ancho * 0.5f - player->ancho * 0.5f;
			float centro_y = ag->y + ag->alto * 0.5f - player->alto * 0.5f;
			player->x += (centro_x - player->x) * 3.5f * dt;
			player->y += (centro_y - player->y) * 3.5f * dt;
			player->ancho *= powf(0.35f, dt);
			player->alto  *= powf(0.35f, dt);
		}
		//Etapa 3: transicion de pantalla negra
		else if (t_global < duracion_asteroides + duracion_caida_agujero + duracion_pantalla_negra) {
			disparo = false;
			//Ocultamos el agujero negro durante la pantalla negra
			if (!fase_negro_iniciada) {
				fase_negro_iniciada = true;
				ag->activo = false;
			}
			t_negro += dt;
		}
		//Etapa 4: reaparicion de la nave en el escenario con fondo rojo
		else if (t_global < duracion_total) {
			disparo = false;
			//Restauramos dimensiones y posicion inicial de la nave
			if (!fase_rojo_iniciada) {
				fase_rojo_iniciada = true;
				dimensiones(t, player, NULL, NULL, NULL, NULL, NULL);
				player->x = (W_ANCHO - player->ancho) * 0.5f;
				player->y = W_ALTO - player->alto - 20.0f;
			}
			t_rojo += dt;
		}
		//Al cumplirse los 60 segundos exactos terminamos el ciclo
		else {
			break;
		}

		//DIBUJADO DE LA CINEMATICA
		BeginDrawing();
		ClearBackground(BLACK);

		//Dibujamos fondo azul, agujero negro, asteroides, balas y nave hasta la caida
		if (t_global < duracion_asteroides + duracion_caida_agujero) {
			if (t->fondo_azul.id > 0) {
				Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_azul.width,
				                        (float)t->fondo_azul.height };
				Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
				DrawTexturePro(t->fondo_azul, src_fondo, dst_fondo,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}

			dibujar_agujero_negro(ag, t);

			//Recorremos y dibujamos los asteroides activos
			for (int i = 0; i < MAX_ASTEROIDES_CINEMATICA; i++) {
				if (asteroides[i].activo && asteroides[i].vida > 0 && t->asteroide_grande.id > 0) {
					Rectangle orig_a = { 0.0f, 0.0f, (float)t->asteroide_grande.width,
					                   (float)t->asteroide_grande.height };
					Rectangle dest_a = { asteroides[i].x, asteroides[i].y,
					                   asteroides[i].ancho, asteroides[i].alto };
					DrawTexturePro(t->asteroide_grande, orig_a, dest_a,
					               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
				}
			}

			dibujar_balas(balas, t);

			//Obtenemos y dibujamos el sprite animado de la nave
			Texture2D sprite_nave = animar_nave(t, player, dt);
			if (sprite_nave.id > 0) {
				Rectangle orig_n = { 0.0f, 0.0f, (float)sprite_nave.width,
				                   (float)sprite_nave.height };
				Rectangle dest_n = { player->x, player->y, player->ancho, player->alto };
				DrawTexturePro(sprite_nave, orig_n, dest_n,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}
		}
		//Dibujamos pantalla negra durante su etapa correspondiente
		else if (t_global < duracion_asteroides + duracion_caida_agujero + duracion_pantalla_negra) {
			ClearBackground(BLACK);
		}
		//Dibujamos el fondo rojo y la nave en los segundos finales
		else {
			if (t->fondo_rojo.id > 0) {
				Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_rojo.width,
				                        (float)t->fondo_rojo.height };
				Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
				DrawTexturePro(t->fondo_rojo, src_fondo, dst_fondo,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}

			Texture2D sprite_nave = animar_nave(t, player, dt);
			if (sprite_nave.id > 0) {
				Rectangle orig_n = { 0.0f, 0.0f, (float)sprite_nave.width,
				                   (float)sprite_nave.height };
				Rectangle dest_n = { player->x, player->y, player->ancho, player->alto };
				DrawTexturePro(sprite_nave, orig_n, dest_n,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}
		}

		EndDrawing();
	}

	//Evitamos advertencias de variables auxiliares y restauramos estado al salir
	(void)duracion_fase_roja;
	(void)t_negro;
	(void)t_rojo;
	disparo = false;
	dimensiones(t, player, NULL, NULL, NULL, NULL, NULL);
	if (a != NULL) StopMusicStream(a->musica_fondo);
}

//Cinematica 2: resplandor blanco, aparicion del jefe quieto y risa previa a la pelea (10 s)
void cinematica_2(Nave *player, Jefe *jefe, Texturas *t, Audio *a){
	//Si no hay datos necesarios o se omite la cinematica retornamos
	if (player == NULL || jefe == NULL || t == NULL) return;
	if (omitir_cinematica) return;

	//Duraciones exactas de cada sub-etapa para sumar 10.0 segundos
	const float duracion_total = 10.0f;
	const float duracion_resplandor = 5.0f;
	const float duracion_jefe_quieto = 2.0f;
	const float duracion_risa = 3.0f;

	//Preparamos al jefe con mallado activo y expresion neutra
	spawn_jefe(jefe, player);
	jefe->x = (W_ANCHO - jefe->ancho) * 0.5f;
	jefe->y = (W_ALTO - jefe->alto) * 0.35f;
	mostrar_mallado_jefe = true;

	//Iniciamos la musica del jefe desde el comienzo de la cinematica
	if (a != NULL){
		a->musica_jefe.looping = true;
		PlayMusicStream(a->musica_jefe);
	}

	float t_global = 0.0f;
	bool risa_iniciada = false;

	//Ciclo principal de la cinematica 2
	while (!WindowShouldClose()){
		float dt = GetFrameTime();

		//Permitimos omitir con teclas de salto si se desea
		if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_TAB)){
			break;
		}
		if (omitir_cinematica) break;

		if (a != NULL){
			UpdateMusicStream(a->musica_jefe);
		}

		t_global += dt;
		if (t_global > duracion_total){
			t_global = duracion_total;
		}

		//Etapa de risa del jefe tras los 5s de resplandor y 2s quieto
		if (t_global >= duracion_resplandor + duracion_jefe_quieto && t_global < duracion_total){
			if (!risa_iniciada){
				risa_iniciada = true;
				iniciarRisaJefe(jefe, a);
			}
			actualizarRisaJefe(jefe, a, dt);
		}

		if (t_global >= duracion_total){
			break;
		}

		//DIBUJADO DE LA CINEMATICA 2
		BeginDrawing();
		if (t_global < duracion_resplandor){
			//Resplandor blanco durante los primeros 5 segundos
			ClearBackground(RAYWHITE);
		} else {
			//Fondo rojo mientras el jefe esta quieto y luego se rie
			if (t->fondo_rojo.id > 0){
				Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_rojo.width,
				                        (float)t->fondo_rojo.height };
				Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
				DrawTexturePro(t->fondo_rojo, src_fondo, dst_fondo,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			} else {
				ClearBackground(BLACK);
			}
			dibujar_jefe(jefe, player);
		}
		EndDrawing();
	}

	//Limpiamos risa y dejamos la musica lista para la pelea del jefe
	(void)duracion_risa;
	detenerRisaJefe(jefe, a, 0);
	usarExpresionRostro(jefe, ROSTRO_NEUTRO);
	mostrar_mallado_jefe = true;
	if (a != NULL) StopMusicStream(a->musica_jefe);
}

//Cinematica 3: eliminacion del jefe, animacion de nave, nave_off con musica de menu y negro 
void cinematica_3(Nave *player, Jefe *jefe, Texturas *t, Audio *a){
	//Si no hay datos necesarios o se omite la cinematica retornamos
	if (player == NULL || jefe == NULL || t == NULL) return;
	if (omitir_cinematica) return;

	//Duraciones exactas para completar 30.0 segundos
	const float duracion_total = 30.0f;
	const float duracion_jefe_eliminacion = 5.0f;
	const float duracion_boca_jefe = 0.30f;
	const float duracion_nave_alterna = 5.0f;
	const float duracion_nave_off = 10.0f;
	const float duracion_negro_final = 10.0f;

	//Restauramos posicion base de la nave
	player->x = (W_ANCHO - player->ancho) * 0.5f;
	player->y = W_ALTO - player->alto - 40.0f;

	//Preparamos al jefe quieto, en forma base, sin mallado y con boca abierta
	jefe->vida = 1;
	jefe->fase = 1;
	jefe->x = (W_ANCHO - jefe->ancho) * 0.5f;
	jefe->y = (W_ALTO - jefe->alto) * 0.35f;
	mostrar_mallado_jefe = false;
	usarExpresionRostro(jefe, ROSTRO_NEUTRO);
	abrirBocaCircularRostro(jefe, 0.12f);

	//Reproducimos el sonido de eliminacion del jefe al iniciar esta etapa
	if (a != NULL){
		PlaySound(a->jefe_eliminacion);
	}

	float t_global = 0.0f;
	float t_sprite_n = 0.0f;
	bool usar_n2 = false;
	bool jefe_visible = true;
	bool musica_menu_iniciada = false;

	//Ciclo principal de la cinematica 3
	while (!WindowShouldClose()){
		float dt = GetFrameTime();

		if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_TAB)){
			break;
		}
		if (omitir_cinematica) break;

		t_global += dt;
		if (t_global > duracion_total){
			t_global = duracion_total;
		}

		//Etapa 1 (0 a 5s): boca abierta 0.30s y luego el jefe desaparece
		if (t_global < duracion_jefe_eliminacion){
			if (t_global >= duracion_boca_jefe && jefe_visible){
				jefe_visible = false;
				jefe->vida = 0;
				resetBaseRostro(jefe);
			}
		}
		//Etapa 2 (5 a 10s): nave intercalando entre N_1 y N_2
		else if (t_global < duracion_jefe_eliminacion + duracion_nave_alterna){
			jefe_visible = false;
			t_sprite_n += dt;
			if (t_sprite_n >= 0.25f){
				t_sprite_n -= 0.25f;
				usar_n2 = !usar_n2;
			}
		}
		//Etapa 3 (10 a 20s): nave_off y musica de menu (musica_fondo)
		else if (t_global < duracion_jefe_eliminacion + duracion_nave_alterna + duracion_nave_off){
			if (!musica_menu_iniciada && a != NULL){
				musica_menu_iniciada = true;
				a->musica_fondo.looping = true;
				PlayMusicStream(a->musica_fondo);
			}
			if (a != NULL){
				UpdateMusicStream(a->musica_fondo);
			}
		}
		//Etapa 4 (20 a 30s): pantalla negra y apagado de musica del menu
		else if (t_global < duracion_total){
			if (a != NULL && musica_menu_iniciada){
				StopMusicStream(a->musica_fondo);
				musica_menu_iniciada = false;
			}
		}
		else {
			break;
		}

		//DIBUJADO DE LA CINEMATICA 3
		BeginDrawing();
		ClearBackground(BLACK);

		if (t_global < duracion_jefe_eliminacion){
			if (t->fondo_rojo.id > 0){
				Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_rojo.width,
				                        (float)t->fondo_rojo.height };
				Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
				DrawTexturePro(t->fondo_rojo, src_fondo, dst_fondo,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}
			if (jefe_visible){
				dibujar_jefe(jefe, player);
			}
		}
		else if (t_global < duracion_jefe_eliminacion + duracion_nave_alterna){
			if (t->fondo_rojo.id > 0){
				Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_rojo.width,
				                        (float)t->fondo_rojo.height };
				Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
				DrawTexturePro(t->fondo_rojo, src_fondo, dst_fondo,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}
			Texture2D sp = usar_n2 ? t->nave_2 : t->nave_1;
			if (sp.id > 0){
				Rectangle orig_n = { 0.0f, 0.0f, (float)sp.width, (float)sp.height };
				Rectangle dest_n = { player->x, player->y, player->ancho, player->alto };
				DrawTexturePro(sp, orig_n, dest_n, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}
		}
		else if (t_global < duracion_jefe_eliminacion + duracion_nave_alterna + duracion_nave_off){
			if (t->fondo_rojo.id > 0){
				Rectangle src_fondo = { 0.0f, 0.0f, (float)t->fondo_rojo.width,
				                        (float)t->fondo_rojo.height };
				Rectangle dst_fondo = { 0.0f, 0.0f, (float)W_ANCHO, (float)W_ALTO };
				DrawTexturePro(t->fondo_rojo, src_fondo, dst_fondo,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}
			if (t->nave_off.id > 0){
				Rectangle orig_n = { 0.0f, 0.0f, (float)t->nave_off.width,
				                   (float)t->nave_off.height };
				Rectangle dest_n = { player->x, player->y, player->ancho, player->alto };
				DrawTexturePro(t->nave_off, orig_n, dest_n,
				               (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
			}
		}
		else {
			ClearBackground(BLACK);
		}

		EndDrawing();
	}

	//Restauramos estado al finalizar la cinematica 3
	(void)duracion_negro_final;
	jefe->vida = 0;
	mostrar_mallado_jefe = true;
	resetBaseRostro(jefe);
	if (a != NULL){
		StopSound(a->jefe_eliminacion);
		StopMusicStream(a->musica_fondo);
	}
}
