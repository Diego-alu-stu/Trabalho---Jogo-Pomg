/******************************************************************************

Testando os códigos. O Pomg

*******************************************************************************/
#include "bibtela.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <locale.h>

#define LINHAS 24
#define COLUNAS 80
#define TAM_RAQUETE 4

static void mover_raquete_auto(int *r_x, int bola_x, int tam_raquete, int linhas) {
	if (bola_x > *r_x + 1 && *r_x + tam_raquete - 1 < linhas - 2) {
		(*r_x)++;
	} else if (bola_x < *r_x + 1 && *r_x > 1) {
		(*r_x)--;
	}
}

static void desenhar_cenario_estatico(int pontos_p1, int pontos_p2) {
	// Desenha a borda da quadra
	xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);

	// Renderiza Placar
	xyprintint(1, 25, "P1: %d", pontos_p1);
	xyprint(1, 38, "|");
	xyprintint(1, 45, "P2: %d", pontos_p2);

	// Desenha a rede central pontilhada
	for (int i = 2; i < LINHAS - 1; i += 2) {
		xyprint(i, COLUNAS / 2, "|");
	}
}

static void apagar_elementos_moveis(int prev_r1_x, int prev_r2_x, int prev_bola_x, int prev_bola_y) {
	// Apaga raquetes anteriores
	xyvline(3, prev_r1_x, prev_r1_x + TAM_RAQUETE - 1, " ");
	xyvline(COLUNAS - 4, prev_r2_x, prev_r2_x + TAM_RAQUETE - 1, " ");

	// Restaura caractere da rede caso a bola tenha passado exatamente no centro
	if (prev_bola_y == COLUNAS / 2 && prev_bola_x >= 2 && prev_bola_x < LINHAS - 1 && prev_bola_x % 2 == 0) {
		xyprint(prev_bola_x, prev_bola_y, "|");
	} else {
		xyprintch(prev_bola_x, prev_bola_y, ' ');
	}
}

static void desenhar_elementos_moveis(int r1_x, int r2_x, int bola_x, int bola_y) {
	// Renderiza as Raquetes
	xyvline(3, r1_x, r1_x + TAM_RAQUETE - 1, "█");
	xyvline(COLUNAS - 4, r2_x, r2_x + TAM_RAQUETE - 1, "█");

	// Renderiza a Bola na matriz
	xyprintch(bola_x, bola_y, 'O');
}

int main(void) {
	setlocale(LC_ALL, "");
	srand((unsigned int) time(NULL));

	init_screen(LINHAS, COLUNAS);

	int jogador = 0;
	curs_set(1);
	echo();
	xyprint(1, 2, "Escolha um jogador(1 ou 2): ");

	while (1) {
		xyscanfint(1, 30, "%d", &jogador);
		if (jogador == 1 || jogador == 2) {
			break;
		}
		clear_screen();
		xyprint(1, 2, "Tente novamente(1 ou 2): ");
		flushinp();
	}

	curs_set(0);
	noecho();
	nodelay(my_screen, TRUE);
	flushinp();

	// Posições iniciais das raquetes na matriz
	int r1_x = 10;
	int r2_x = 10;

	// Coordenadas da bola (centro da matriz)
	int bola_x = LINHAS / 2;
	int bola_y = COLUNAS / 2;

	// Vetores de velocidade da bola
	int vx = (rand() % 2 == 0) ? 1 : -1;
	int vy = (rand() % 2 == 0) ? 1 : -1;

	// Placar
	int pontos_p1 = 0;
	int pontos_p2 = 0;

	clear_screen();
	desenhar_cenario_estatico(pontos_p1, pontos_p2);
	desenhar_elementos_moveis(r1_x, r2_x, bola_x, bola_y);
	refresh_screen();

	while (pontos_p1 < 5 && pontos_p2 < 5) {
		int prev_r1_x = r1_x;
		int prev_r2_x = r2_x;
		int prev_bola_x = bola_x;
		int prev_bola_y = bola_y;
		int prev_p1 = pontos_p1;
		int prev_p2 = pontos_p2;

		// Controle do jogador escolhido e movimentação automática da outra raquete
		if (jogador == 1) {
			atualizar_raquete_esquerda(&r1_x, TAM_RAQUETE, LINHAS);
			mover_raquete_auto(&r2_x, bola_x, TAM_RAQUETE, LINHAS);
		} else {
			atualizar_raquete_direita(&r2_x, TAM_RAQUETE, LINHAS);
			mover_raquete_auto(&r1_x, bola_x, TAM_RAQUETE, LINHAS);
		}

		// Atualização da posição da bola
		bola_x += vx;
		bola_y += vy;

		// Colisão com as bordas superior e inferior da matriz
		if (bola_x <= 1 || bola_x >= LINHAS - 2) {
			vx = -vx;
		}

		// Colisão com a Raquete 1 (Esquerda)
		if (bola_y == 4 && bola_x >= r1_x && bola_x <= r1_x + TAM_RAQUETE - 1) {
			vy = -vy;
		}

		// Colisão com a Raquete 2 (Direita)
		if (bola_y == COLUNAS - 5 && bola_x >= r2_x && bola_x <= r2_x + TAM_RAQUETE - 1) {
			vy = -vy;
		}

		// Ponto do Jogador 2 (Bola passou da esquerda)
		if (bola_y <= 1) {
			pontos_p2++;
			if (pontos_p2 == 5) {
				break;
			}
			bola_x = LINHAS / 2;
			bola_y = COLUNAS / 2;
			vy = 1;
			vx = (rand() % 2 == 0) ? 1 : -1;
		}

		// Ponto do Jogador 1 (Bola passou da direita)
		if (bola_y >= COLUNAS - 2) {
			pontos_p1++;
			if (pontos_p1 == 5) {
				break;
			}
			bola_x = LINHAS / 2;
			bola_y = COLUNAS / 2;
			vy = -1;
			vx = (rand() % 2 == 0) ? 1 : -1;
		}

		apagar_elementos_moveis(prev_r1_x, prev_r2_x, prev_bola_x, prev_bola_y);

		if (pontos_p1 != prev_p1 || pontos_p2 != prev_p2) {
			xyprintint(1, 25, "P1: %d", pontos_p1);
			xyprintint(1, 45, "P2: %d", pontos_p2);
		}

		desenhar_elementos_moveis(r1_x, r2_x, bola_x, bola_y);
		refresh_screen();

		usleep(45000); // ~22 FPS estáveis
	}

	clear_screen();
	curs_set(1);
	echo();
	nodelay(my_screen, FALSE);
	flushinp();
	xywindow(4, 4, LINHAS - 4, COLUNAS - 4, 1);
	xyprint(10, 35, "FIM DE JOGO");
	char msg_placar[80];
	snprintf(msg_placar, sizeof(msg_placar), "Placar Final: P1 [%d] x [%d] P2", pontos_p1, pontos_p2);
	xyprint(12, 24, msg_placar);
	if(pontos_p1 > pontos_p2) {
		xyprint(13, 34, "Parabens jogador 1!");
	}
	else {
		xyprint(13, 23, "Parabens jogador 2!");
	}
	xyprint(15, 23, "Pressione qualquer tecla para sair...");
	xygetch(15, 60);

	end_screen();
	return 0;
}
