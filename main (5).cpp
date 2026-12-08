#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>
#include <algorithm>
#include <fstream>
#include <vector>      // para guardar el camino de la solucion
#include <optional>
#include <string>      // necesario para std::to_string
#include "Grafo.hpp"   // matriz de adyacencia
#include "Estado.hpp"  // clase Estado
#include "algortmoA.hpp"  //algoritmo A*
#include "Boton.hpp"   //clase Boton

using namespace std;

int main() {
    //  ventana grande (1000x700), el tablero de 450x450 queda centrado
    const float ANCHO = 1000.f, ALTO = 700.f;
    const float OFFX = (ANCHO - 450.f) / 2.f;   // 275
    const float OFFY = (ALTO  - 450.f) / 2.f;   // 125

    sf::RenderWindow window(sf::VideoMode({1000, 700}), "8-Puzzle");//dice cuanto de va a abrir la ventana
    window.setFramerateLimit(60);

   // ----LA FUENTE VT323 ----
    sf::Font font;
    if (!font.openFromFile("VT323/VT323-Regular.ttf") &&!font.openFromFile("../VT323/VT323-Regular.ttf")) {
        std::cerr << "No se pudo cargar la fuente 'VT323-Regular.ttf'\n";
        return -1;
    }
    font.setSmooth(false);

    // ---- IMAGEN DE FONDO (si no la encuentra, usa un color liso) ----
    sf::Texture texFondo;
    bool hayFondo = texFondo.loadFromFile("imagenes/fondo.jpg") || texFondo.loadFromFile("../imagenes/fondo.jpg");
    if (!hayFondo) {
        std::cerr << "No se pudo cargar 'imagenes/fondo.jpg', se usa color liso\n";
    }
    texFondo.setSmooth(false);   // para que la imagen pixelada no se vea borrosa
    sf::Sprite fondo(texFondo);
    if (hayFondo) {
        // estira la imagen para cubrir toda la ventana
        fondo.setScale({ANCHO / texFondo.getSize().x, ALTO / texFondo.getSize().y});
    }

    // ---- PALETA: el color de la ficha n es paleta[n - 1] ----
    const sf::Color paleta[8] = {
        sf::Color(247, 221, 213),  // 1 PEONY
        sf::Color(216, 164, 175),  // 2 DUSTY ROSE
        sf::Color(107, 64, 59),    // 3 CACAO
        sf::Color(204, 195, 209),  // 4 LAVENDER
        sf::Color(193, 188, 119),  // 5 LEAF
        sf::Color(128, 0, 32),     // 6 ROJO BORGOÑA
        sf::Color(101, 97, 63),    // 7 JUNGLE
        sf::Color(175, 184, 205)   // 8 SKY
    };
    // true = fondo oscuro -> texto blanco; false = fondo claro -> texto negro
    const bool textoBlanco[8] = { false, false, true, false, false, true, true, false };

    // Tablero inicial (0 representa el espacio vacio)
    const Estado meta(std::array<int, 9>{1, 2, 3, 4, 5, 6, 7, 8, 0}); // tablero meta
    array<int, 9> tablero = meta.aleatorio(60).obtener();
    const float tileSize = 150.f;

    // ---- Variables para el grafo y el A* ----
    Grafo grafo; // matriz de adyacencia 9x9
    vector<Estado> camino;  // pasos de la solucion
    size_t paso = 0;             // en que paso de la solucion vamos
    bool resolviendo = false;    // true mientras se anima la solucion
    sf::Clock reloj;             // controla la velocidad de la animacion

    // ----  pantallas y dificultad ----
    enum class Pantalla {Inicio,Menu,Nivel,Preparacion,Juego,Pausa,Victoria,GameOver,Puntuaciones};  // NUEVO: Pausa
    enum class Dificultad { Facil, Dificil };
    Pantalla pantalla = Pantalla::Inicio;
    Dificultad dificultad = Dificultad::Facil;
    sf::Clock relojPreparacion;
    float tiempoPreparacion = 6.f;
    bool resolucionAutomatica = false;
    bool puntuacionRegistrada = false;

    // ----  datos de la partida (HUD) ----
    int puntos = 0;              // puntuacion de la partida
    int vidas = 3;               // vidas restantes
    int fichaSugerida = 0;       // numero de la ficha sugerida (0 = sin sugerencia)
    sf::Clock relojPartida;      // tiempo de la partida actual (se reinicia en cada tablero)
    float tiempoBase = 0.f;      // NUEVO: segundos ya jugados antes de la ultima pausa (sf::Clock no se puede pausar)
    float limiteTiempo = 300.f;  // segundos por tablero (Facil 300, Dificil 180)
    
    struct Registro { string nivel; int puntos; };// para el historial de puntuaciones 
    vector<Registro> puntuaciones;// guardar puntuaciones 

    // ----  BOTONES ----
    // Menu principal
    Boton botonStart (font, "Start",   {400.f, 290.f}, {200.f, 60.f});
    Boton botonPuntuacionesMenu(font, "Puntuaciones", {400.f, 370.f}, {200.f, 60.f});
    Boton botonSalir (font, "Salir",   {400.f, 450.f}, {200.f, 60.f});
    Boton botonPuntuacionesAtras(font, "Atras", {400.f, 540.f}, {200.f, 60.f});
    // Seleccion de nivel
    Boton botonFacil (font, "Facil",   {400.f, 300.f}, {200.f, 60.f});
    Boton botonDificil(font,"Dificil", {400.f, 380.f}, {200.f, 60.f});
    Boton botonAtras (font, "Atras",   {400.f, 460.f}, {200.f, 60.f});
    // Panel del juego (a la derecha del tablero)
    Boton botonSugerencia(font, "Sugerencia", {760.f, 140.f}, {190.f, 60.f});
    Boton botonNuevo     (font, "Nuevo",      {760.f, 220.f}, {190.f, 60.f});
    Boton botonResolver  (font, "Resolver",   {760.f, 300.f}, {190.f, 60.f});
    Boton botonMenu      (font, "Menu",       {760.f, 380.f}, {190.f, 60.f});
    Boton botonPausa     (font, "Pausa",      {760.f, 460.f}, {190.f, 60.f});   // NUEVO
    // NUEVO: pantalla de pausa
    Boton botonContinuar (font, "Continuar",  {400.f, 300.f}, {200.f, 60.f});
    Boton botonPausaMenu (font, "Menu",       {400.f, 380.f}, {200.f, 60.f});
    //victoria
    Boton botonVolverJugar(font, "Volver a jugar",    {250.f, 480.f}, {220.f, 60.f});
    Boton botonVictoriaMenu(font, "Menu principal",    {530.f, 480.f}, {220.f, 60.f});
    // Game Over
    Boton botonReintentar(font, "Start",      {300.f, 480.f}, {180.f, 60.f});
    Boton botonVolver    (font, "Back",       {520.f, 480.f}, {180.f, 60.f});

    // ----  funciones auxiliares (lambdas) ----

    // Crea un texto listo para dibujar; si centrado=true, (x,y) es el centro del texto
    auto crearTexto = [&](const string& contenido, unsigned int tam, float x, float y,
                          sf::Color color, bool centrado) {
        sf::Text t(font, contenido, tam);
        t.setFillColor(color);
        if (centrado) {
            sf::FloatRect caja = t.getLocalBounds();
            t.setOrigin({caja.position.x + caja.size.x / 2.f,
                         caja.position.y + caja.size.y / 2.f});
        }
        t.setPosition({x, y});
        return t;
    };

    // Dibuja un corazon sencillo (dos circulos y un triangulo) para las vidas
    auto dibujarCorazon = [&](float x, float y) {
        sf::Color rosa(232, 90, 130);
        sf::CircleShape c1(9.f), c2(9.f);
        c1.setFillColor(rosa); c2.setFillColor(rosa);
        c1.setPosition({x, y});
        c2.setPosition({x + 14.f, y});
        sf::ConvexShape punta(3);
        punta.setPoint(0, {x + 1.f,  y + 12.f});
        punta.setPoint(1, {x + 31.f, y + 12.f});
        punta.setPoint(2, {x + 16.f, y + 30.f});
        punta.setFillColor(rosa);
        window.draw(c1); window.draw(c2); window.draw(punta);
    };

    // Calcula el primer paso del A* y guarda la ficha a resaltar
    auto sugerirMovimiento = [&]() {
        vector<Estado> ruta = Astrella(Estado(tablero), meta);   // variable local, no toca "camino"
        if (ruta.size() > 1) {
            int hueco = Estado(tablero).posicionVacio();
            fichaSugerida = ruta[1].obtener()[hueco];   // la ficha que pasa al hueco en el siguiente paso
        }
    };

    // Mezcla un tablero nuevo y reinicia el tiempo (no toca puntos ni vidas)
    auto nuevoTablero = [&]() {
        tablero = meta.aleatorio(60).obtener();
        camino.clear();
        fichaSugerida = 0;
        resolviendo = false;
        tiempoBase = 0.f;          // NUEVO: el tablero nuevo empieza con tiempo en cero
        relojPartida.restart();
    };

    // NUEVO: segundos jugados en el tablero actual (lo acumulado antes de pausar + lo que lleva corriendo el reloj)
    auto tiempoTranscurrido = [&]() {
        return tiempoBase + relojPartida.getElapsedTime().asSeconds();
    };

    // NUEVO: pausa la partida: guarda el tiempo jugado y congela el juego
    auto pausarPartida = [&]() {
        tiempoBase += relojPartida.getElapsedTime().asSeconds();
        pantalla = Pantalla::Pausa;
    };

    // NUEVO: reanuda la partida: el reloj vuelve a contar desde cero, pero tiempoBase conserva lo jugado
    auto reanudarPartida = [&]() {
        relojPartida.restart();
        reloj.restart();           // la animacion del A* continua sin saltarse pasos
        pantalla = Pantalla::Juego;
    };

    // Empieza una partida completa con la dificultad elegida
    auto empezarPartida = [&](Dificultad d) {
        dificultad = d;
        limiteTiempo = (d == Dificultad::Facil)? 300.f : 180.f;
        puntos = 0;
        vidas = 3;
        puntuacionRegistrada = false;
        nuevoTablero();
        relojPreparacion.restart();
        pantalla = Pantalla::Preparacion;
    };

    // guardar las puntuaciones en el archivo de texto.
    auto cargarPuntuaciones = [&]() {
        puntuaciones.clear();
        ifstream archivo("puntuaciones.txt");
        Registro r;
        while (archivo >> r.nivel >> r.puntos) {
            puntuaciones.push_back(r);
        }
        sort(puntuaciones.begin(), puntuaciones.end(),
            [](const Registro& a, const Registro& b) {
                return a.puntos > b.puntos;
        });

    };

    // Registra la puntuación obtenida al finalizar una partida.
    auto registrarPuntuacion = [&]() {

        if (puntuacionRegistrada)
            return;

        string nivel = (dificultad == Dificultad::Facil)
            ? "Facil" : "Dificil";

        puntuaciones.push_back({nivel, puntos});

        sort(puntuaciones.begin(), puntuaciones.end(),
            [](const Registro& a, const Registro& b) {
                return a.puntos > b.puntos;
            });

        if (puntuaciones.size() > 5)
            puntuaciones.resize(5);

        ofstream archivo("puntuaciones.txt");

        for (const auto& r : puntuaciones)
            archivo << r.nivel << " " << r.puntos << "\n";

        puntuacionRegistrada = true;
    };
    cargarPuntuaciones();

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {//para mantener el juego corriendo
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // ---- TECLADO ----
            if (const auto* tecla = event->getIf<sf::Event::KeyPressed>()) {

                // en la pantalla de inicio, cualquier tecla pasa al menu
                if (pantalla == Pantalla::Inicio) {
                    pantalla = Pantalla::Menu;
                }
                else if (pantalla == Pantalla::Juego) {
                    // tecla ESPACIO = resolver con A*
                    if (tecla->code == sf::Keyboard::Key::Space && !resolviendo) {
                        camino = Astrella(Estado(tablero), meta);  // si no hay solucion regresa vacio
                        if (camino.empty()) {
                            cout << "Este tablero no tiene solucion" << endl;
                        }
                        if (camino.size() > 1) {
                            paso = 0;
                            resolviendo = true;
                            fichaSugerida = 0;
                            reloj.restart();
                        }
                    }

                    // tecla R = nuevo juego aleatorio
                    if (tecla->code == sf::Keyboard::Key::R && !resolviendo) {
                        nuevoTablero();
                    }

                    // tecla H = sugerir un movimiento (igual que el boton)
                    if (tecla->code == sf::Keyboard::Key::H && !resolviendo) {
                        sugerirMovimiento();
                        puntos = max(0, puntos - 10);   // usar la sugerencia cuesta 10 puntos
                    }

                    // NUEVO: tecla P o ESC = pausar (funciona tambien mientras el A* resuelve)
                    if (tecla->code == sf::Keyboard::Key::P || tecla->code == sf::Keyboard::Key::Escape) {
                        pausarPartida();
                    }
                }
                // NUEVO: en pausa, P o ESC = continuar
                else if (pantalla == Pantalla::Pausa) {
                    if (tecla->code == sf::Keyboard::Key::P || tecla->code == sf::Keyboard::Key::Escape) {
                        reanudarPartida();
                    }
                }
            }

            // ---- MOUSE ----
            // Detectar clic para mover ficha()
            if (const auto* mover = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mover->button == sf::Mouse::Button::Left) {

                    if (pantalla == Pantalla::Inicio) {
                        pantalla = Pantalla::Menu;   // un clic pasa al menu
                    }
                    else if (pantalla == Pantalla::Menu) {
                        if (botonStart.contiene(mover->position)) {
                            pantalla = Pantalla::Nivel;
                        }
                        else if (botonPuntuacionesMenu.contiene(mover->position)) {
                            cargarPuntuaciones();
                            pantalla = Pantalla::Puntuaciones;
                        }
                        else if (botonSalir.contiene(mover->position)) {
                            window.close();
                        }
                    }
                    else if (pantalla == Pantalla::Nivel) {
                        if (botonFacil.contiene(mover->position))        empezarPartida(Dificultad::Facil);
                        else if (botonDificil.contiene(mover->position)) empezarPartida(Dificultad::Dificil);
                        else if (botonAtras.contiene(mover->position))   pantalla = Pantalla::Menu;
                    }
                    else if (pantalla == Pantalla::Puntuaciones) {
                        if (botonPuntuacionesAtras.contiene(mover->position)) {
                            pantalla = Pantalla::Menu;
                        }
                    }
                    else if (pantalla == Pantalla::Victoria) {
                        if (botonVolverJugar.contiene(mover->position)) {
                            empezarPartida(dificultad);
                        }
                        else if (botonVictoriaMenu.contiene(mover->position)) {
                            pantalla = Pantalla::Menu;
                        }
                    }
                    else if (pantalla == Pantalla::GameOver) {
                        if (botonReintentar.contiene(mover->position)) pantalla = Pantalla::Nivel;
                        else if (botonVolver.contiene(mover->position)) pantalla = Pantalla::Menu;
                    }
                    // NUEVO: botones de la pantalla de pausa
                    else if (pantalla == Pantalla::Pausa) {
                        if (botonContinuar.contiene(mover->position)) {
                            reanudarPartida();
                        }
                        else if (botonPausaMenu.contiene(mover->position)) {
                            resolviendo = false;       // se cancela la solucion automatica si estaba en curso
                            pantalla = Pantalla::Menu;
                        }
                    }
                    else if (pantalla == Pantalla::Juego) {

                        // ---- botones del panel (el boton Menu siempre funciona) ----
                        if (botonMenu.contiene(mover->position)) {
                            resolviendo = false;
                            pantalla = Pantalla::Menu;
                        }
                        // NUEVO: el boton Pausa tambien funciona siempre
                        else if (botonPausa.contiene(mover->position)) {
                            pausarPartida();
                        }
                        // "!resolviendo" bloquea los clics mientras el A* anima la solucion
                        else if (!resolviendo) {
                            if (botonSugerencia.contiene(mover->position)) {
                                sugerirMovimiento();
                                puntos = max(0, puntos - 10);   // usar la sugerencia cuesta 10 puntos
                            }
                            else if (botonNuevo.contiene(mover->position)) {
                                nuevoTablero();
                            }
                            else if (botonResolver.contiene(mover->position)) {
                                camino = Astrella(Estado(tablero), meta);
                                if (camino.size() > 1) {
                                    paso = 0;
                                    resolviendo = true;
                                    fichaSugerida = 0;
                                    reloj.restart();
                                }
                            }
                            else {
                                // ---- clic en el TABLERO: se resta el desplazamiento del centrado ----
                                int mx = mover->position.x - static_cast<int>(OFFX);
                                int my = mover->position.y - static_cast<int>(OFFY);

                                if (mx >= 0 && mx < 450 && my >= 0 && my < 450) {
                                    //// Calcula las coordenadas de píxeles a Fila y Columna
                                    int columna = mx / static_cast<int>(tileSize);
                                    int renglon = my / static_cast<int>(tileSize);
                                    int clickedIdficha = renglon * 3 + columna;//Convierte fila y columna a la posición lineal

                                    // Buscar donde esta el espacio vacio (0)
                                    //----"EL MOVIMIENTO"----
                                    auto it = find(tablero.begin(), tablero.end(), 0);
                                    int posiobjficha = static_cast<int>(distance(tablero.begin(), it));

                                    // Verificar si son adyacentes consultando la matriz de adyacencia del grafo
                                    if (grafo.EsAdyacente(clickedIdficha, posiobjficha)) {
                                        std::swap(tablero[clickedIdficha], tablero[posiobjficha]);
                                        //swap: si el movimiento es válido, intercambia
                                        //las posiciones de la ficha cliqueada y el cero, alterando el estado del tablero.
                                        fichaSugerida = 0;   // al mover, se quita la sugerencia

                                        // NUEVO: ¿el jugador resolvio el tablero?
                                        if (Estado(tablero) == meta) {
                                            int restante = static_cast<int>(
                                                limiteTiempo - tiempoTranscurrido()   // NUEVO: descuenta las pausas
                                            );
                                             // La bonificación solo se entrega si el jugador resolvió el tablero manualmente.
                                            if (!resolucionAutomatica)
                                                puntos += 100 + max(0, restante);
                                            registrarPuntuacion();
                                            pantalla = Pantalla::Victoria;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // animacion de la solucion (un paso cada 0.4 segundos)
        if (pantalla == Pantalla::Juego && resolviendo && reloj.getElapsedTime().asSeconds() > 0.4f) {
            ++paso;
            tablero = camino[paso].obtener();// el tablero pasa al siguiente estado del camino
            reloj.restart();
            if (paso + 1 >= camino.size()){
                resolviendo = false;  // llegó al estado objetivo.
                // La resolución automática no agrega puntos de victoria.
                // Solo guarda la puntuación que el jugador ya tenía.
                if (Estado(tablero) == meta) {
                    registrarPuntuacion();
                    pantalla = Pantalla::Victoria;
                }
                resolucionAutomatica = false; // llego a la meta        
            }
        }

        //  si se acaba el tiempo pierdes una vida y se mezcla otro tablero
        float tiempoRestante = limiteTiempo - tiempoTranscurrido();   // NUEVO: no cuenta el tiempo en pausa
        if (pantalla == Pantalla::Juego && !resolviendo && tiempoRestante <= 0.f) {
            --vidas;
            if (vidas <= 0){
                registrarPuntuacion();
                pantalla = Pantalla::GameOver;
            }
            else nuevoTablero();
        }

        // Tiempo de visualizacion del tablero objetivo
        if (pantalla == Pantalla::Preparacion) {

            if (relojPreparacion.getElapsedTime().asSeconds()
                >= tiempoPreparacion) {

                tiempoBase = 0.f;   // NUEVO
                relojPartida.restart();

                pantalla = Pantalla::Juego;
            }
        }

        // ---- DIBUJO ----
        window.clear(sf::Color(248, 245, 235));//fondo
        if (hayFondo) window.draw(fondo);      // imagen de fondo en todas las pantallas

        if (pantalla == Pantalla::Inicio) {
            //  nombre del juego antes del menu
            window.draw(crearTexto("8-PUZZLE", 160, ANCHO / 2.f, 250.f, sf::Color(220, 79, 124), true));
            window.draw(crearTexto("Haz clic o presiona una tecla para empezar", 40,ANCHO / 2.f, 420.f, sf::Color(98, 30, 62), true));
        }
        else if (pantalla == Pantalla::Menu) {
            window.draw(crearTexto("8-PUZZLE", 120, ANCHO / 2.f, 200.f, sf::Color(220, 79, 124), true));
            botonStart.dibujar(window);
            botonPuntuacionesMenu.dibujar(window);
            botonSalir.dibujar(window);
        }
        else if (pantalla == Pantalla::Puntuaciones) {
            window.draw(crearTexto("MEJORES 5 PUNTUACIONES", 75, ANCHO / 2.f, 130.f, sf::Color(220, 79, 124), true));
            if (puntuaciones.empty()) {
                window.draw(crearTexto("Aun no hay puntuaciones guardadas",
                    45, ANCHO / 2.f, 300.f, sf::Color(98, 30, 62), true));
            }
            else {
                for (size_t i = 0; i < puntuaciones.size(); ++i) {
                    string linea = to_string(i + 1) + ".  " + puntuaciones[i].nivel + "  -  " + to_string(puntuaciones[i].puntos) + " puntos";
                    window.draw(crearTexto(linea, 45, ANCHO / 2.f,230.f + static_cast<float>(i) * 55.f,sf::Color(98, 30, 62), true));
                }
            }
            botonPuntuacionesAtras.dibujar(window);
        }
        else if (pantalla == Pantalla::Nivel) {
            window.draw(crearTexto("Elige el nivel", 90, ANCHO / 2.f, 200.f, sf::Color(220, 79, 124), true));
            botonFacil.dibujar(window);
            botonDificil.dibujar(window);
            botonAtras.dibujar(window);
        }
        else if (pantalla == Pantalla::GameOver) {
            window.draw(crearTexto("GAME OVER", 150, ANCHO / 2.f, 250.f, sf::Color(220, 79, 124), true));
            window.draw(crearTexto("Puntos: " + to_string(puntos), 60, ANCHO / 2.f, 380.f, sf::Color(98, 30, 62), true));
            botonReintentar.dibujar(window);
            botonVolver.dibujar(window);
        }
        else if (pantalla == Pantalla::Victoria) {

            window.draw(crearTexto(
                "FELICIDADES!",
                120, ANCHO / 2.f, 220.f,
                sf::Color(220, 79, 124), true
            ));

            window.draw(crearTexto(
                "LO LOGRASTE!",
                75, ANCHO / 2.f, 320.f,
                sf::Color(98, 30, 62), true
            ));

            window.draw(crearTexto(
                "Puntuacion: " + to_string(puntos),
                50, ANCHO / 2.f, 390.f,
                sf::Color(98, 30, 62), true
            ));

            botonVolverJugar.dibujar(window);
            botonVictoriaMenu.dibujar(window);
        }
        else if (pantalla == Pantalla::Preparacion) { // muestra tablero final
            window.draw(crearTexto(
                "PREPARATE!",
                100, ANCHO / 2.f, 110.f,
                sf::Color(220, 79, 124), true
            ));
            window.draw(crearTexto(
                "Este es el orden correcto del puzzle",
                40, ANCHO / 2.f, 200.f,
                sf::Color(98, 30, 62), true
            ));
            array<int, 9> objetivo = meta.obtener();
            float tam = 100.f;
            float inicioX = 350.f;
            float inicioY = 260.f;
            sf::RectangleShape ficha({tam - 5.f, tam - 5.f});
            for (int i = 0; i < 9; i++) {
                int fila = i / 3;
                int columna = i % 3;
                ficha.setPosition({
                    inicioX + columna * tam,
                    inicioY + fila * tam
                });
                if (objetivo[i] == 0) {
                    ficha.setFillColor(sf::Color(230, 225, 220));
                }
                else {
                    ficha.setFillColor(paleta[objetivo[i] - 1]);
                }
                window.draw(ficha);

                // Mostrar numeros solamente en nivel Facil
                if (dificultad == Dificultad::Facil && objetivo[i] != 0) {

                    int indice = objetivo[i] - 1;

                    window.draw(crearTexto(
                        to_string(objetivo[i]),
                        65,
                        inicioX + columna * tam + tam / 2,
                        inicioY + fila * tam + tam / 2,
                        textoBlanco[indice] ? sf::Color::White : sf::Color::Black,
                        true
                    ));
                }
            }

            //tiempo que se muestra el resultado
            int segundos = max(0, static_cast<int>(
                tiempoPreparacion -
                relojPreparacion.getElapsedTime().asSeconds()
            ));
            window.draw(crearTexto(
                "Comenzando en: " + to_string(segundos + 1),
                45, ANCHO / 2.f, 610.f,
                sf::Color(220, 79, 124), true
            ));
        }
        else if (pantalla == Pantalla::Juego || pantalla == Pantalla::Pausa) {   // NUEVO: en pausa se dibuja congelado

            // ----HUD en la esquina superior izquierda ----
            int segundos = max(0, static_cast<int>(tiempoRestante));
            string tiempoTexto = to_string(segundos / 60) + ":" + (segundos % 60 < 10 ? "0" : "") + to_string(segundos % 60);
            string nombreNivel = (dificultad == Dificultad::Facil) ? "Facil" : "Dificil";

            window.draw(crearTexto("Nivel: " + nombreNivel,  40, 20.f, 15.f, sf::Color(98, 30, 62), false));
            window.draw(crearTexto("Puntos: " + to_string(puntos), 40, 20.f, 55.f, sf::Color(98, 30, 62), false));
            window.draw(crearTexto("Tiempo: " + tiempoTexto, 40, 20.f, 95.f, sf::Color(98, 30, 62), false));
            for (int v = 0; v < vidas; ++v) {
                dibujarCorazon(20.f + v * 40.f, 145.f);   // un corazon por vida
            }

            // Dibujar las 8 fichas
            sf::RectangleShape tile({tileSize - 6.f, tileSize - 6.f});
            for (int i = 0; i < 9; ++i) {
                if (tablero[i] == 0) continue;//cuadro vacio(si encuentra el 0 lo salta)

                int row = i / 3;
                int col = i % 3;
                int indice = tablero[i] - 1;   // 0..7, indice en la paleta

                //crea los cuadros con espacio entre ellos (6 pixeles)
                tile.setPosition({OFFX + col * tileSize + 3.f, OFFY + row * tileSize + 3.f});
                tile.setFillColor(paleta[indice]);

                // borde amarillo si es la ficha sugerida
                if (tablero[i] == fichaSugerida) {
                    tile.setOutlineThickness(-8.f);   // negativo = el borde queda hacia adentro
                    tile.setOutlineColor(sf::Color(255, 200, 0));
                } else {
                    tile.setOutlineThickness(0.f);
                }

                window.draw(tile);

                //  en nivel Dificil las fichas NO llevan numero, solo color
                if (dificultad == Dificultad::Facil) {
                    // ---- TEXTO CON LA FUENTE PIXEL ----
                    sf::Text text(font, std::to_string(tablero[i]), 90);
                    text.setFillColor(textoBlanco[indice] ? sf::Color::White : sf::Color::Black);

                    // ---- CENTRADO DEL TEXTO ----
                    sf::FloatRect textBounds = text.getLocalBounds();
                    text.setOrigin({textBounds.position.x + textBounds.size.x / 2.f,textBounds.position.y + textBounds.size.y / 2.f});
                    text.setPosition({OFFX + col * tileSize + tileSize / 2.f, OFFY + row * tileSize + tileSize / 2.f});

                    // Dibujar primero el cuadro de la ficha y encima el texto
                    window.draw(text);
                }
            }

            //botones del panel
            botonSugerencia.dibujar(window);
            botonNuevo.dibujar(window);
            botonResolver.dibujar(window);
            botonMenu.dibujar(window);
            botonPausa.dibujar(window);   // NUEVO
        }

        // NUEVO: capa de pausa encima del juego congelado.
        // Es casi opaca para que no se pueda ver/pensar el tablero con el tiempo detenido.
        if (pantalla == Pantalla::Pausa) {
            sf::RectangleShape capa({ANCHO, ALTO});
            capa.setFillColor(sf::Color(248, 245, 235, 240));
            window.draw(capa);

            window.draw(crearTexto("PAUSA", 140, ANCHO / 2.f, 170.f, sf::Color(220, 79, 124), true));
            botonContinuar.dibujar(window);
            botonPausaMenu.dibujar(window);
            window.draw(crearTexto("Tambien puedes presionar P o ESC", 35, ANCHO / 2.f, 480.f, sf::Color(98, 30, 62), true));
        }

        window.display();//resultado final
    }

    return 0;
}