#include "raylib.h"
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <cstring>
using namespace std;

#define FIREBRINK

#define UP 0 
#define DOWN 1
#define LEFT 2
#define RIGTH 3


#define SCREEN_WIDTH 800 // largura x
#define SCREEN_HEIGTH 600 // comprimento y

#define RECT_WIDTH 100.0f //largura retangulo
#define RECT_HEIGTH 20.0f //comprimento  retangulo

#define SPEED 400.0f // velocidade de movimentacao da barra

#define RAIO 12
#define MAX_BLOCOS 100

#define MAX_JOGADORES 100

using namespace std;

struct Posicao {
       float x;
       float y;
};
struct Barra {
    Posicao posicao; 
    float largura; 
    float altura;
    float velocidadeX;
    Texture2D imagem;
};
struct Bola {
    Posicao posicao;
    float raio;
    float velocidadeX;
    float velocidadeY;
    bool presa;
};

struct Bloco{
  Posicao posicao;
    float velocidadeX;
    float velocidadeY;
    int vida;
    bool ativo;
    float largura;
    float altura;
    int corAleatoria;
};

struct Fase{
  Bloco blocos[MAX_BLOCOS];
  int qtdBlocos;
  int nivel;
  int modo;
  int blocosAtivos;
  int pontosBonus;
  int multiplicadores;
  int capacidadeMaxima;
};
struct Jogador{
  char nome[50];
  char data[20]; // [17/11/2025]
  int pontuacao;
  int tempoJogado;
  int vidas;
  
};
struct Ranking{ 
  Jogador jogadores[MAX_JOGADORES];
  int qtdJogadores;
};
void ColisaoParedeB(Bola *bola) {
    if (bola->posicao.x < bola->raio + 20) {
        bola->posicao.x = bola->raio + 20;
        bola->velocidadeX *= -1;
    }
    if (bola->posicao.x > SCREEN_WIDTH - bola->raio -20) {
        bola->posicao.x = SCREEN_WIDTH - bola->raio -20;
        bola->velocidadeX *= -1;
    }
    if (bola->posicao.y < bola->raio +23) {
        bola->posicao.y = bola->raio +23;
        bola->velocidadeY *= -1;
    }
}
 void colisaoBolaBarra(Bola *bola, Barra *barra) {
    Rectangle rectBarra = { barra->posicao.x, barra->posicao.y, barra->largura, barra->altura };

    if (CheckCollisionCircleRec((Vector2){bola->posicao.x, bola->posicao.y}, bola->raio, rectBarra)) {
        if (bola->velocidadeY > 0) {
            // Reposiciona a bola acima da barra
            bola->posicao.y = barra->posicao.y - bola->raio;
            bola->velocidadeY *= -1;

            // Calcula saída horizontal proporcional ao ponto de impacto
            float centro_barra = barra->posicao.x + barra->largura / 2.0f;
            float impacto_relativo = (bola->posicao.x - centro_barra) / (barra->largura / 2.0f);

            bola->velocidadeX = impacto_relativo * 250.0f; // ajuste de velocidade
        }
    }
}

  void quebrarBloco(Bola *bola, Bloco *bloco, Fase * fase) {
    if (!bloco->ativo){
      return;
    } 

    Rectangle rectBloco = { bloco->posicao.x, bloco->posicao.y, bloco->largura, bloco->altura };

    if (CheckCollisionCircleRec((Vector2){bola->posicao.x, bola->posicao.y}, bola->raio, rectBloco)) {
       bloco->vida--; // reduz vida
        if (bloco->vida <= 0) {
            bloco->ativo = false; // só desativa quando vida chega a 0
            fase->blocosAtivos--;
        }
        bola->velocidadeY *= -1;
    }
}
void inicializarBloco(Bloco *bloco, float posicaoX, float posicaoY, int vida) {
    float bloco_largura = 60.0f;
    float bloco_altura = 20.0f;

    static bool seedInicializado = false;
    if (!seedInicializado) {
        srand(time(0));
        seedInicializado = true;
    }
    
    bloco->posicao.x = posicaoX;
    bloco->posicao.y = posicaoY;
    bloco->vida = vida;
    bloco->ativo = true;
    bloco->largura = bloco_largura;
    bloco->altura = bloco_altura;
    bloco->corAleatoria = rand() % 12;
}


void inicializarFaseFacil(Fase *fase,int numeroFase, Barra *barra, Texture2D imagemFacilG){
    fase->qtdBlocos = 0;
    fase->blocosAtivos = 0;
    fase->modo = 1;
    fase->nivel = numeroFase;

    barra->imagem = imagemFacilG;
    barra->largura = 150;
    barra->altura = RECT_HEIGTH;
    barra->posicao.x =SCREEN_WIDTH/2.0f - barra->largura/2.0f;
    barra->posicao.y =SCREEN_HEIGTH - 50.0f;

    int linhas = 2 + numeroFase;
    int colunas = 10;

    fase->capacidadeMaxima = linhas * colunas;
    if (fase->capacidadeMaxima > MAX_BLOCOS){
        fase->capacidadeMaxima = MAX_BLOCOS;
    }


    const float bloco_largura = 60.0f;
    const float bloco_altura = 20.0f;
    float espacamentoX = 6.0f;
    float espacamentoY = 6.0f;
    float inicioX = (SCREEN_WIDTH - (colunas * bloco_largura + (colunas - 1) * espacamentoX)) / 2.0f;
    float inicioY = 50.0f;

    for (int i = 0; i < linhas && fase->qtdBlocos < fase->capacidadeMaxima; i++){
        for (int j = 0; j < colunas && fase->qtdBlocos < fase->capacidadeMaxima; j++){
            float x = inicioX + j * (bloco_largura + espacamentoX);
            float y = inicioY + i * (bloco_altura + espacamentoY);
 
            int vida = 1;
            int aleatorio = GetRandomValue(0, 100);

            if (numeroFase >= 2){
                if (aleatorio < 20){
                    vida = 1;
                } else if (aleatorio < 50){
                    vida = 1;
                } else {
                    vida = 1;
                }
            } else {
                if (aleatorio < 30){
                    vida = 1;
                } else {
                    vida = 1;
                }
            }

            inicializarBloco(&fase->blocos[fase->qtdBlocos], x, y, vida);
            fase->qtdBlocos++;
            fase->blocosAtivos++;
        }
    }
}
void inicializarFaseMedia(Fase *fase,int numeroFase, Barra *barra, Texture2D imagemMedioM){
    fase->qtdBlocos = 0;
    fase->blocosAtivos = 0;
     fase->modo = 2;
    fase->nivel = numeroFase;
    
    barra->imagem = imagemMedioM;
    barra->largura = 100;
    barra->altura = RECT_HEIGTH;
    barra->posicao.x =SCREEN_WIDTH/2.0f - barra->largura/2.0f;
    barra->posicao.y =SCREEN_HEIGTH - 50.0f;

    int linhas = 5 + numeroFase;
    int colunas = 10;
    
    fase->capacidadeMaxima = linhas * colunas;

      if (fase->capacidadeMaxima > MAX_BLOCOS){
        fase->capacidadeMaxima = MAX_BLOCOS;
      }


    const float bloco_largura = 60.0f;
    const float bloco_altura = 20.0f;
    float espacamentoX = 6.0f;
    float espacamentoY = 6.0f;
    float inicioX = (SCREEN_WIDTH - (colunas * bloco_largura + (colunas - 1) * espacamentoX)) / 2.0f;
    float inicioY = 50.0f;

    for (int i = 0; i < linhas && fase->qtdBlocos < fase->capacidadeMaxima; i++){
        for (int j = 0; j < colunas && fase->qtdBlocos < fase->capacidadeMaxima; j++){
            float x = inicioX + j * (bloco_largura + espacamentoX);
            float y = inicioY + i * (bloco_altura + espacamentoY);
 
            int vida = 1;
            int aleatorio = GetRandomValue(0, 100);

            if (numeroFase >= 2){
                if (aleatorio < 20){
                    vida = 2;
                } else if (aleatorio < 50){
                    vida = 2;
                } else {
                    vida = 1;
                }
            } else {
                if (aleatorio < 30){
                    vida = 2;
                } else {
                    vida = 2;
                }
            }

            inicializarBloco(&fase->blocos[fase->qtdBlocos], x, y, vida);
            fase->qtdBlocos++;
            fase->blocosAtivos++;
        }
    }
}
void inicializarFaseDificil(Fase *fase, int numeroFase, Barra *barra,Texture2D imagemDificilP){
      fase->qtdBlocos =0;
      fase->blocosAtivos =0;
      fase->modo = 3;
      fase->nivel = numeroFase;

      barra->imagem = imagemDificilP;
      barra->largura = 70;
      barra->altura = RECT_HEIGTH;
      barra->posicao.x =SCREEN_WIDTH/2.0f - barra->largura/2.0f;
      barra->posicao.y =SCREEN_HEIGTH - 50.0f;

      int linha = 6 + numeroFase;
      int coluna = 11;

      fase->capacidadeMaxima = linha * coluna;
        if (fase->capacidadeMaxima > MAX_BLOCOS){
            fase->capacidadeMaxima = MAX_BLOCOS;
        }


      const float bloco_largura = 60.0f;
      const float bloco_altura = 20.0f;
      float espacamentoX = 6.0f;
      float espacamentoY = 6.0f;
      float inicioX = (SCREEN_WIDTH - (coluna * bloco_largura + (coluna - 1) * espacamentoX)) / 2.0f;
      float inicioY = 50.0f;

      for (int i = 0; i < linha && fase->qtdBlocos < fase->capacidadeMaxima; i++) {
      for (int j = 0; j < coluna && fase->qtdBlocos < fase->capacidadeMaxima; j++) {
          float x = inicioX + j * (bloco_largura + espacamentoX);
          float y = inicioY + i * (bloco_altura + espacamentoY);

          int vida = 1;
          int aleatorio = GetRandomValue(0, 100);

          if (numeroFase >= 2){
              if (aleatorio < 20){
                  vida = 3;
              } else if (aleatorio < 50){
                  vida = 3;
              } else {
                  vida = 1;
              }
          } else {
              if (aleatorio < 30){
                  vida = 3;
              } else{
                  vida = 2;
              }
          }

          inicializarBloco(&fase->blocos[fase->qtdBlocos], x, y, vida);
          fase->qtdBlocos++;
          fase->blocosAtivos++;
      }
  }
}

void SoltarBolinha(Bola *bola, float velocidade_base){
    if(bola->presa == false){
      return;
    }
    if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)||IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)||IsKeyDown(KEY_SPACE)){
        
        bola->velocidadeX = velocidade_base * 0.5f;
        bola->velocidadeY = -velocidade_base;
        
        bola->presa = false;
       
    } 
     
}
void AtualizarBolinha(Bola *bola,float delta_time){
    if(bola->presa == false){

      bola->posicao.x += bola->velocidadeX * delta_time;
      bola->posicao.y += bola->velocidadeY * delta_time;
       
    }
    ColisaoParedeB(bola);

}
void VerificarBolaCaiu(Bola *bola, Barra *barra, int *vidas, bool *gameOver){
    if (bola->posicao.y > SCREEN_HEIGTH - bola->raio){
        (*vidas)--; // perde uma vida
        if (*vidas <= 0){
            *gameOver = true; // ativa fim de jogo
        } else{
            bola->presa = true; // volta a ficar presa na barra
            bola->velocidadeX = 0;
            bola->velocidadeY = 0;
            bola->posicao.x = barra->posicao.x + barra->largura / 2.0f;
            bola->posicao.y = barra->posicao.y - bola->raio;
        }
    }
}



void ColisaoParede(Barra *barra){

    if(barra->posicao.x < 20){
        barra->posicao.x = 20; // checa colisao na esquerda
    }
    else if(barra->posicao.x + barra->largura > SCREEN_WIDTH -20){
        barra->posicao.x =SCREEN_WIDTH  - barra->largura -20; // checa colisao na direita
    }
}


void MovimentarRetangulo(Barra * barra, float dt){
    if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)){
        barra->posicao.x -= SPEED * dt;
    }
    if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)){
        barra->posicao.x += SPEED * dt;
    } 
    ColisaoParede(barra);
}
void inicializarRanking(Ranking *ranking) {
    ranking->qtdJogadores = 0;
    for (int i = 0; i < MAX_JOGADORES; i++) {
        ranking->jogadores[i].pontuacao = 0;
        ranking->jogadores[i].tempoJogado = 0;
        ranking->jogadores[i].vidas = 0;
        strcpy(ranking->jogadores[i].nome, "");
        strcpy(ranking->jogadores[i].data, "");
    }
}

void adicionarJogadorRanking(Ranking *ranking, Jogador jogador) {
    if (ranking->qtdJogadores < MAX_JOGADORES) {
        ranking->jogadores[ranking->qtdJogadores] = jogador;
        ranking->qtdJogadores++;
    } else {
        int menorIndice = 0;
        int menorPontuacao = ranking->jogadores[0].pontuacao;

        for (int i = 1; i < MAX_JOGADORES; i++) {
            if (ranking->jogadores[i].pontuacao < menorPontuacao) {
                menorPontuacao = ranking->jogadores[i].pontuacao;
                menorIndice = i;
            }
        }

        if (jogador.pontuacao > menorPontuacao) {
            ranking->jogadores[menorIndice] = jogador;
        }
    }

    ordenarRanking(ranking);
}

void ordenarRanking(Ranking *ranking) {
    for (int i = 0; i < ranking->qtdJogadores - 1; i++) {
        for (int j = 0; j < ranking->qtdJogadores - i - 1; j++) {
            if (ranking->jogadores[j].pontuacao < ranking->jogadores[j + 1].pontuacao) {
                Jogador temp = ranking->jogadores[j];
                ranking->jogadores[j] = ranking->jogadores[j + 1];
                ranking->jogadores[j + 1] = temp;
            }
        }
    }
}

void salvarRanking(Ranking *ranking, const char *arquivo) {
    ofstream file(arquivo);
    if (!file.is_open()) return;

    file << ranking->qtdJogadores << "\n";

    for (int i = 0; i < ranking->qtdJogadores; i++) {
        file << ranking->jogadores[i].nome << "\n";
        file << ranking->jogadores[i].data << "\n";
        file << ranking->jogadores[i].pontuacao << "\n";
        file << ranking->jogadores[i].tempoJogado << "\n";
        file << ranking->jogadores[i].vidas << "\n";
    }

    file.close();
}

void carregarRanking(Ranking *ranking, const char *arquivo) {
    ifstream file(arquivo);
    if (!file.is_open()) {
        inicializarRanking(ranking);
        return;
    }

    file >> ranking->qtdJogadores;
    file.ignore();

    if (ranking->qtdJogadores > MAX_JOGADORES) {
        ranking->qtdJogadores = MAX_JOGADORES;
    }

    for (int i = 0; i < ranking->qtdJogadores; i++) {
        file.getline(ranking->jogadores[i].nome, 50);
        file.getline(ranking->jogadores[i].data, 20);
        file >> ranking->jogadores[i].pontuacao;
        file >> ranking->jogadores[i].tempoJogado;
        file >> ranking->jogadores[i].vidas;
        file.ignore();
    }

    file.close();
}

void desenharRanking(Ranking *ranking) {
    ClearBackground(RAYWHITE);

    DrawText("RANKING", SCREEN_WIDTH / 2 - 100, 30, 50, DARKBLUE);

    DrawText("Posicao", 50, 100, 20, BLACK);
    DrawText("Nome", 120, 100, 20, BLACK);
    DrawText("Pontos", 350, 100, 20, BLACK);
    DrawText("Tempo", 470, 100, 20, BLACK);
    DrawText("Data", 580, 100, 20, BLACK);

    DrawLine(40, 125, SCREEN_WIDTH - 40, 125, BLACK);

    for (int i = 0; i < ranking->qtdJogadores && i < 8; i++) {
        int y = 140 + i * 40;

        DrawText(TextFormat("%d", i + 1), 60, y, 20, DARKGRAY);
        DrawText(ranking->jogadores[i].nome, 120, y, 20, BLACK);
        DrawText(TextFormat("%d", ranking->jogadores[i].pontuacao), 350, y, 20, BLACK);
        DrawText(TextFormat("%ds", ranking->jogadores[i].tempoJogado), 470, y, 20, BLACK);
        DrawText(ranking->jogadores[i].data, 580, y, 16, DARKGRAY);
    }

    if (ranking->qtdJogadores == 0) {
        DrawText("Nenhum registro ainda!", SCREEN_WIDTH / 2 - 120, 250, 25, GRAY);
        DrawText("Nenhum registro registrado", SCREEN_WIDTH / 2 - 120, 250, 25, GRAY);
    }

    DrawText("Pressione ESC para voltar", SCREEN_WIDTH / 2 - 140, SCREEN_HEIGTH - 40, 20, GRAY);
    DrawText("Pressione ESC e volte", SCREEN_WIDTH / 2 - 140, SCREEN_HEIGTH - 40, 20, GRAY);
}
void menu(Fase *fase, Ranking *ranking, Texture2D menuI, Barra *barra, Texture2D barraG, Texture2D barraM, Texture2D barraP, Ranking *ranking){
  int opcao = 0;
   while (true){
     BeginDrawing();
     ClearBackground(RAYWHITE);
     DrawTexture(menuI,SCREEN_WIDTH/2 - menuI.width/2,SCREEN_HEIGTH/2 - menuI.height/2,WHITE);
     DrawText("MENU PRINCIPAL", SCREEN_WIDTH/2 - MeasureText("MENU PRINCIPAL", 30)/2, 100, 30, DARKBLUE); 
     DrawText("1 - Fase Fácil", SCREEN_WIDTH/2 - 100, 200, 20, DARKBLUE); 
     DrawText("2 - Fase Média", SCREEN_WIDTH/2 - 100, 240, 20, DARKBLUE);
     DrawText("3 - Fase Difícil", SCREEN_WIDTH/2 - 100, 280, 20, DARKBLUE);
     DrawText("4 - Ranking", SCREEN_WIDTH/2 -100,320,20,DARKBLUE);

      EndDrawing();
      if (IsKeyPressed(KEY_ONE)){
         opcao = 1; 
      } 
      if (IsKeyPressed(KEY_TWO)){
        opcao = 2; 
      }
      if (IsKeyPressed(KEY_THREE)){
        opcao = 3;
      }
      switch (opcao){ 

        case 1: 
         inicializarFaseFacil(fase, 1, barra, barraG);
         return; 
        case 2: 
         inicializarFaseMedia(fase, 1, barra, barraM);  
         return; 
        case 3: 
         inicializarFaseDificil(fase, 1,  barra, barraP); 
         return; 
        case 4: 
         desenharRanking(ranking);
         break;
      }
    }
}

  int main(){

    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGTH, "paredes");
    InitAudioDevice();
    SetTargetFPS(60);

    
    Texture2D gameOverImg = LoadTexture("gameover.png");
    Texture2D barraG = LoadTexture("imagembarra.png");
    Texture2D barraM = LoadTexture("imagembarraM.png");
    Texture2D barraP = LoadTexture("imagembarraP.png");
    Texture2D imagemF  = LoadTexture("imagemF.png");
    Texture2D menuI = LoadTexture("imagemDeInicioT.png");
    Music  somJogo = LoadMusicStream("somDoJogo.mp3");
    Sound somDerrota  = LoadSound("somDerrota.mp3");
    Color PRATA = {192, 192, 192, 255};

    Vector2 posC = { SCREEN_WIDTH/2.0f, SCREEN_HEIGTH - 70.0f };
    Bola bola = { {posC.x, posC.y}, RAIO, 0.0f, 0.0f, true };

    Barra barra;

    Fase fase;
    Ranking ranking;

    int vidas = 3;
    bool gameOver = false;
    int numeroFase =1;
    menu(&fase, &ranking, menuI, &barra, barraG, barraM, barraP);
    PlayMusicStream(somJogo);

    while (!WindowShouldClose()){
        
        float dt = GetFrameTime();

        UpdateMusicStream(somJogo);

        // Atualização do jogo se não estiver em game over
        if (!gameOver){
            
            MovimentarRetangulo(&barra, dt);

            if (bola.presa){
              bola.posicao.x = barra.posicao.x + barra.largura / 2.0f;bola.posicao.y = barra.posicao.y - bola.raio;
            }

            SoltarBolinha(&bola, 250.0f);
            AtualizarBolinha(&bola, dt);
            colisaoBolaBarra(&bola, &barra);
            VerificarBolaCaiu(&bola, &barra, &vidas, &gameOver);

            for (int i = 0; i < fase.qtdBlocos; i++) {
                quebrarBloco(&bola, &fase.blocos[i],&fase);
            }
            // reposiciona bola presa na barra
        }
        if(fase.blocosAtivos == 0){
            numeroFase++; // avança para próxima fase

            if (fase.modo == 1){
                inicializarFaseFacil(&fase, numeroFase, &barra, barraG);

            } else if (fase.modo == 2){
                inicializarFaseMedia(&fase, numeroFase, &barra, barraM);
            } else if (fase.modo == 3){
                inicializarFaseDificil(&fase, numeroFase,  &barra, barraP);
            }

            // reposiciona bola presa na barra
            bola.presa = true;
            bola.velocidadeX = 0;
            bola.velocidadeY = 0;
            bola.posicao.x = barra.posicao.x + barra.largura / 2.0f;
            bola.posicao.y = barra.posicao.y - bola.raio;
        }
    

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if(gameOver){

          if (IsMusicStreamPlaying(somJogo)){
              PauseMusicStream(somJogo);
          }
            DrawTexture(gameOverImg,SCREEN_WIDTH/2 - gameOverImg.width/2,SCREEN_HEIGTH/2 - gameOverImg.height/2,WHITE);

            if(!IsSoundPlaying(somDerrota)){
                PlaySound(somDerrota);
            }

                if(IsKeyPressed(KEY_ENTER)){
                vidas = 3;
                gameOver = false;

                StopSound(somDerrota);
                ResumeMusicStream(somJogo);

                menu(&fase,&ranking, menuI, &barra, barraG, barraM, barraP);
                // reposiciona bola
                bola.presa = true;
                bola.velocidadeX = 0;
                bola.velocidadeY = 0;
                bola.posicao.x = barra.posicao.x + barra.largura / 2.0f;
                bola.posicao.y = barra.posicao.y - bola.raio;
             }
          }else {
                
                DrawTexture(imagemF,SCREEN_WIDTH/2 - imagemF.width/2, SCREEN_HEIGTH/2 - imagemF.height/2, WHITE);
                float escala = (float)barra.largura / barra.imagem.width;
                DrawTextureEx(barra.imagem, (Vector2){ barra.posicao.x, barra.posicao.y }, 0, escala, WHITE);
                DrawCircleV((Vector2){bola.posicao.x, bola.posicao.y},bola.raio, BLACK);
              

            for (int i = 0; i < fase.qtdBlocos; i++){
              
                Bloco b = fase.blocos[i];
                if (b.ativo) {
                    Color cor;
                    switch (b.corAleatoria) {
                        case 0:  cor = RED; break;
                        case 1:  cor = BLUE; break;
                        case 2:  cor = GREEN; break;
                        case 3:  cor = YELLOW; break;
                        case 4:  cor = ORANGE; break;
                        case 5:  cor = PURPLE; break;
                        case 6:  cor = PINK; break;
                        case 7:  cor = BROWN; break;
                        case 8:  cor = GOLD; break;
                        case 9:  cor = LIME; break;
                        case 10: cor = SKYBLUE; break;
                        case 11: cor = DARKBLUE; break;
                        default: cor = GRAY; break;
                    }
                    DrawRectangle(b.posicao.x, b.posicao.y,
                                  b.largura, b.altura, cor);
                  }
              }
          } 
       

        // Exemplo de paredes (comentadas)
        // DrawRectangle(0, 0, SCREEN_WIDTH, 10, PRATA);                   // topo
        // DrawRectangle(0, SCREEN_HEIGTH - 10, SCREEN_WIDTH, 10, PRATA);  // base
        // DrawRectangle(0, 0, 10, SCREEN_HEIGTH, PRATA);                  // esquerda
        // DrawRectangle(SCREEN_WIDTH - 10, 0, 10, SCREEN_HEIGTH, PRATA);  // direita

          EndDrawing();
    }

    // Liberação de recursos
    UnloadMusicStream(somJogo);
    UnloadSound(somDerrota);
    UnloadTexture(gameOverImg);
    UnloadTexture(imagemF);
    CloseWindow();

    return 0;
  }

