#include<stdio.h>
#include<raylib.h> 
#include<math.h>
#include<stdbool.h> //Para mas tecnicismo con las variables booleanas 
#include<time.h> //Libreria para poder medir el tiempo y variables aleatorias

//raygui: Para la interfaz grafica (vidas, vida jefe y escudo)
//DATOS DE LA VENTANA
#define W_ANCHO 600 
#define W_ALTO 800 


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
float static cadencia_nave = 0.5f;
#define BALAS 120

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
Texturas cargar_texturas();
void liberar_texturas(Texturas *t);
void dimensiones(Texturas *t, Nave *player, Verde *verde,
	Amarillo *amarillo, Jefe *jefe);

//Musica y efectos de sonido 
Audio cargar_audio();
void liberar_audio(Audio *a);

//Animaciones de la nave y los enemigos 
Texture2D animar_nave(Texturas *t,Nave *player, float dt);
Texture2D animar_verde(Texturas *t, float dt);
Texture2D animar_amarillo(Texturas *t, float dt);

//Hibotx de la nave y los enemigos, y funcion para detectar colisiones
Rectangle hitbox_nave();
Rectangle hitbox_verde(Verde *alien);
Rectangle hitbox_amarillo(Amarillo *alien);
void colisiones(Nave *player, Verde *verde, Amarillo *amarillo,
                         Bala balas[], Audio *audio);

//Funciones de Spawn 
void spawn_verde(Verde *alien, int dir_x, float vel, float paso_y);
void spawn_amarillo(Amarillo *alien, int dir_x, float vel,float vel_bala,
					float intervalo, int dano_disparo);
void spawn_jefe();

//Movimiento de la nave y los enemigos
void mover_nave(Nave *player, float dt);
void mover_verde(Verde *alien, Nave *player, int dano_nave, float dt);
void mover_amarillo(Amarillo *alien, Bala balas[], Texturas *t, float dt);
void mover_jefe(Jefe *alien);

//Balas 
void crear_bala(Bala balas[], float x, float y, float dy, float vel,
                float ancho, float alto);
void mover_balas(Bala balas[], float dt);
void disparo_doble(Nave *p, Bala balas[],Texturas *t, //Disparo de la nave
                   Audio *audio, float dt);
void dibujar_balas(Bala balas[],Texturas *t); 
//Funcion del escudo 
void usar_escudo(Nave *player, float dt);

//FUNCIONES PRINCIPALES DEL JUEGO
void start_game();
void menu();
void pelea_aliens();
void pelea_jefe();
void game_over();
void cinematica_1();
void cinematica_2();
void cinematica_3();

int main(int argc, char const *argv[]){
	InitWindow(W_ANCHO,W_ALTO, "Proyecto Dead Space");
	InitAudioDevice(); //Inicializamos el dispositivo de audio
	SetTargetFPS(60); //Establecemos a que FPS ira el juego

//Cargamos texturas y audio despues de Init Window y antes de empezar el juego
	Texturas t = cargar_texturas();
	Audio a = cargar_audio();

	Nave player = {0};
	Amarillo amarillo = {0};
	Verde verde = {0};
	Jefe jefe = {0};

	dimensiones(&t,&player,&verde,&amarillo,&jefe);

	//Liberamos todo antes de cerrar 
	liberar_audio(&a);
	liberar_texturas(&t);

	CloseAudioDevice(); //Finalizamos el dispositivo de audio
	CloseWindow();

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
    //Liberamos texturas del fondo
    UnloadTexture(t->fondo_azul);
    UnloadTexture(t->fondo_rojo);
    //Liberamos texturas del jefe

}

void start_game(){
	while(!WindowShouldClose());
}

void dimensiones(Texturas *t, Nave *player, Verde *verde,
	Amarillo *amarillo, Jefe *jefe){
	//OJO: El Texture2D maneja width y height, no ancho y alto
	float escalaNave = 0.10f;
	float escalaAlien = 0.08;
	float escalaJefe = 0.30;

	//Dimensiones de la nave principal
	player->ancho = t->nave_1.width * escalaNave;
    player->alto  = t->nave_1.height * escalaNave;

	//Dimensiones del alien amarillo
	amarillo->ancho = t->amarillo_1.width * escalaAlien;
    amarillo->alto  = t->amarillo_1.height * escalaAlien;
	
	//Dimensiones del alien verde
	verde->ancho = t->verde_1.width * escalaAlien;
	verde->alto = t->verde_1.height * escalaAlien;

	//Dimensiones del jefe 
	jefe->ancho = t->jefe.width * escalaJefe;
    jefe->alto  = t->jefe.height * escalaJefe;
}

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

Rectangle hitbox_nave(Nave *player) {
    //Si la nave no fue creada y su vida esta en cero
    if (player == NULL || player->vida <= 0) {
//Retornamos un rectangulo que no ocupe espacio
        return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f };
    }
//Si la nave esta creada y aún tiene vida, retornamos su hitbox
    return (Rectangle){ player->x, player->y, player->ancho, player->alto };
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

void colisiones(Nave *player, Verde *verde, Amarillo *amarillo,
                         Bala balas[], Audio *audio){
	
}

void spawn_verde(Verde *alien, int dir_x, float vel, float paso_y){
	//Si no existe el struct aun retornamos
	if (alien == NULL) return;
	//Definimos vida
    alien->vida = 1;
    //Donde empieza y como se desplaza
    alien->y = 0.0f;
    alien->dy = paso_y;
//Si la dir_x da positivo se desplazara a la derecha, si no, a la izquierda    
    if(dir_x >= 0) alien->dir_x = 1;
    else alien->dir_x = 0;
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
    else alien->dir_x = 0;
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
        float w = t->amarillo_bala.width * 0.12f;
        float h = t->amarillo_bala.height * 0.12f;
        //PREGUNTAR QUE HACE ESTA PARTE
        float bx = alien->x + alien->ancho * 0.5f - w * 0.5f;
        float by = alien->y + alien->alto;
        //Mandamos a crear la bala del alien
        crear_bala(balas, bx, by, 1.0f, alien->vel_disparo, w, h);
        alien->disparo++;
    }
}
