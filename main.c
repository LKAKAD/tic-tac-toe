#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 *@brief créer/vide la grille
 * @param tab tableau imbriquer en 3x3
 */
void reseat_grille(char tab[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int y = 0; y < 3; y++) {
            tab[i][y] = '.';
        }
    }
}

/**
 * @brief affiche les score de joueur et des match nul
 * @param score score joueur-1/joueur-2/NUL
 * @param joueur caractere joueur-1/joueur-2
 * @param name nom des joueur (1/2/bot)
 */
void affichage_score(const int score[3], const char joueur[2], char name[3][32]) {
    printf("Score  %c (%s) : %d\t%c (%s) : %d\tNul : %d\n\n",joueur[0], name[0], score[0],joueur[1], name[1], score[1],score[2]);
}

/**
 * @brief affichage du jeux
 * @param tab tableau imbriquer en 3x3
 * @param joueur caractere joueur-1/joueur-2
 * @param score score joueur-1/joueur-2/NUL
 * @param name nom des joueur (1/2/bot)
 */
void affichage(char tab[3][3], const char joueur[2], const int score[3], char name[3][32]) {
    printf("\nMORPION / DELUXE\n");
    printf("---------------------------------\n\n");
    affichage_score(score, joueur, name);
    printf("\t    X=1     X=2     X=3\n");
    for (int i = 0; i < 4; i++) {
        printf("\t+-------+-------+-------+\n");
        if (i<3)
        printf("Y=%d     |   %c   |   %c   |   %c   |\n",i + 1, tab[i][0], tab[i][1], tab[i][2]);
    }
}

/**
 * @brief choisi un mode solo/duo
 * @return 1 ou 2
 */
int mode(void) {
    int j = 0;
    while (true) {
        printf("Choisir le mode de jeu : Solo (1) / Duo (2) : ");
        if (scanf("%d", &j) == 1 && (j == 1 || j == 2)) {
            return j;
        }
        printf("Le choix est invalide.\n");
        while (getchar() != '\n') {}
    }
}

/**
 * @brief placement d'un caractere en fonction de x/y
 * @param tab tableau imbriquer en 3x3
 * @param joueur caractere joueur-1/joueur-2
 * @param nom nom du joueur
 * @return true
 */
bool placement_joueur(char tab[3][3], char joueur, const char *nom) {
    int x, y;
    while (true) {
        printf("%s (%c) joue X,Y (entre 1 et 3) : ", nom, joueur);
        if (scanf("%d %d", &x, &y) == 2 &&
            x >= 1 && x <= 3 && y >= 1 && y <= 3 &&
            tab[y - 1][x - 1] == '.') {
            tab[y - 1][x - 1] = joueur;
            return true;
        }
        printf("Coordonnees invalides ou case occupee.\n");
        while (getchar() != '\n') {}
    }
}

/**
 * @brief un bot qui place aleatoirement son caractere sur une case disponible
 * @param tab tableau imbriquer en 3x3
 * @param joueur caractere joueur-1/bot
 * @return true
 */
bool bot_t1(char tab[3][3], char joueur) {
    while (true) {
        int col = rand() % 3;
        int row = rand() % 3;
        if (tab[row][col] == '.') {
            tab[row][col] = joueur;
            printf("Le bot a joue X=%d, Y=%d\n", col + 1, row + 1);
            return true;
        }
    }
}

/**
 * @brief un bot qui met un caractere sur une ligne ou il y en a deja 2 du même caractere pour finir la partie ou bloquer l'autre joueur
 * @param tab tableau imbriquer en 3x3
 * @param player caractere du bot
 * @param joueur caractere joueur-1/bot
 * @return true
 */
bool bot_t2(char tab[3][3], char player, const char joueur[2]) {
    char priorite[2] = {
        player,
        (joueur[0] == player) ? joueur[1] : joueur[0]
    };

    for (int p = 0; p < 2; p++) {
        char cible = priorite[p];
        for (int y = 0; y < 3; y++) {
            if (tab[y][0] == cible && tab[y][1] == cible && tab[y][2] == '.') { tab[y][2] = player; printf("Le bot a joue X=3, Y=%d\n", y + 1); return true; }
            if (tab[y][2] == cible && tab[y][1] == cible && tab[y][0] == '.') { tab[y][0] = player; printf("Le bot a joue X=1, Y=%d\n", y + 1); return true; }
            if (tab[y][0] == cible && tab[y][2] == cible && tab[y][1] == '.') { tab[y][1] = player; printf("Le bot a joue X=2, Y=%d\n", y + 1); return true; }

            if (tab[0][y] == cible && tab[1][y] == cible && tab[2][y] == '.') { tab[2][y] = player; printf("Le bot a joue X=%d, Y=3\n", y + 1); return true; }
            if (tab[2][y] == cible && tab[1][y] == cible && tab[0][y] == '.') { tab[0][y] = player; printf("Le bot a joue X=%d, Y=1\n", y + 1); return true; }
            if (tab[0][y] == cible && tab[2][y] == cible && tab[1][y] == '.') { tab[1][y] = player; printf("Le bot a joue X=%d, Y=2\n", y + 1); return true; }
        }

        if (tab[0][0] == cible && tab[1][1] == cible && tab[2][2] == '.') { tab[2][2] = player; printf("Le bot a joue X=3, Y=3\n"); return true; }
        if (tab[2][2] == cible && tab[1][1] == cible && tab[0][0] == '.') { tab[0][0] = player; printf("Le bot a joue X=1, Y=1\n"); return true; }
        if (tab[2][2] == cible && tab[0][0] == cible && tab[1][1] == '.') { tab[1][1] = player; printf("Le bot a joue X=2, Y=2\n"); return true; }

        if (tab[0][2] == cible && tab[1][1] == cible && tab[2][0] == '.') { tab[2][0] = player; printf("Le bot a joue X=1, Y=3\n"); return true; }
        if (tab[2][0] == cible && tab[1][1] == cible && tab[0][2] == '.') { tab[0][2] = player; printf("Le bot a joue X=3, Y=1\n"); return true; }
        if (tab[2][0] == cible && tab[0][2] == cible && tab[1][1] == '.') { tab[1][1] = player; printf("Le bot a joue X=2, Y=2\n"); return true; }
    }
    return bot_t1(tab, player);
}

/**
 * @brief choisir une difficulter pour le bot
 * @return 1/2 (facile/difficile)
 */
int difficulter(void) {
    int d = 0;
    while (true) {
        printf("Choisir la difficulte du bot : Facile (1) / Difficile (2) : ");
        if (scanf("%d", &d) == 1 && (d == 1 || d == 2)) {
            return d;
        }
        printf("Le choix est invalide.\n");
        while (getchar() != '\n') {}
    }
}

/**
 * @brief pose la question de rejouer
 * @return 0/1 (non/oui)
 */
int rejouer(void) {
    char c;
    while (true) {
        printf("Rejouer ? (o/n) : ");
        if (scanf(" %c", &c) == 1) {
            if (c == 'o' || c == 'O') return 1;
            if (c == 'n' || c == 'N') return 0;
        }
        printf("Choix invalide.\n");
        while (getchar() != '\n') {}
    }
}

/**
 * @brief verifie les condition pour gagner
 * @param tab tableau imbriquer en 3x3
 * @param joueur caractere joueur-1/joueur-2
 * @param score score joueur-1/joueur-2/NUL
 * @param name nom des joueur (1/2/bot)
 * @return true si quelqu'un a gagner, false sinon
 */
bool resultat(char tab[3][3], const char joueur[2], int score[3], char name[3][32]) {
    for (int i = 0; i < 2; i++) {
        bool gagner = false;
        for (int y = 0; y < 3; y++) {
            if ((tab[y][0] == joueur[i] && tab[y][1] == joueur[i] && tab[y][2] == joueur[i]) ||
                (tab[0][y] == joueur[i] && tab[1][y] == joueur[i] && tab[2][y] == joueur[i])) {
                gagner = true;
            }
        }
        if ((tab[0][0] == joueur[i] && tab[1][1] == joueur[i] && tab[2][2] == joueur[i]) ||
            (tab[0][2] == joueur[i] && tab[1][1] == joueur[i] && tab[2][0] == joueur[i])) {
            gagner = true;
        }

        if (gagner) {
            score[i]++;
            printf("\n%s (%c) a gagne la manche !!\n", name[i], joueur[i]);
            return true;
        }
    }

    int plein = 0;
    for (int i = 0; i < 3; i++) {
        for (int y = 0; y < 3; y++) {
            if (tab[i][y] != '.') {
                plein++;
            }
        }
    }
    if (plein == 9) {
        score[2]++;
        printf("\nMatch nul !\n");
        return true;
    }
    return false;
}

/**
 * @brief demande un nom pour les joueur
 * @param name nom des joueur (1/2/bot)
 * @param mode_jeu fonction qui return 1/2 pour connaitre le mode
 * @return true si le scanf est acceptable
 */
bool pseudo(char name[3][32], int mode_jeu) {
    if (mode_jeu == 1) {
        printf("Choisir un pseudo : ");
        if (scanf(" %31s", name[0]) == 1) {
            snprintf(name[1], sizeof(name[1]), "%s", name[2]);
            return true;
        }
    } else if (mode_jeu == 2) {
        printf("Choisir un nom pour le joueur 1 : ");
        if (scanf(" %31s", name[0]) != 1) {
            return false;
        }
        printf("Choisir un nom pour le joueur 2 : ");
        if (scanf(" %31s", name[1]) != 1) {
            return false;
        }
        return true;
    }
    return false;
}

/**
 * @brief deroulement d'une partie
 * @param tab tableau imbriquer en 3x3
 * @param joueur caractere joueur-1/joueur-2
 * @param score score joueur-1/joueur-2/NUL
 * @param mode_jeu fonction qui return 1/2 pour connaitre le mode
 * @param diff fonction qui return 1/2 pour connaitre la difficulter du bot si mode=1
 * @param name nom des joueur (1/2/bot)
 * @param manche_num fonction qui return la manche a la qu'elle ont est
 * @return True il y a un gagnant ou si il y a Egaliter
 */
bool partie(char tab[3][3], const char joueur[2], int score[3], int mode_jeu, int diff, char name[3][32], int manche_num) {
    int start = (manche_num - 1) % 2;
    char player[2] = { joueur[start], joueur[1 - start] };

    reseat_grille(tab);
    printf("\n--- Manche %d ---\n", manche_num);
    affichage(tab, joueur, score, name);

    for (int i = 0; i < 9; i++) {
        char symbole_actif = player[i % 2];
        int idx = (symbole_actif == joueur[0]) ? 0 : 1;

        printf("Coup %d/9\n", i + 1);
        if (mode_jeu == 2 || idx == 0) {
            placement_joueur(tab, symbole_actif, name[idx]);
        } else if (diff == 1) {
            bot_t1(tab, symbole_actif);
        } else {
            bot_t2(tab, symbole_actif, joueur);
        }

        affichage(tab, joueur, score, name);
        if (resultat(tab, joueur, score, name)) {
            break;
        }
    }

    if (score[0] > score[1]) {
        printf("\nEN TETE : %s !\n", name[0]);
    } else if (score[1] > score[0]) {
        printf("\nEN TETE : %s !\n", name[1]);
    } else {
        printf("\nEGALITE AUX POINTS !\n");
    }
    return true;
}

int main(void) {
    srand((unsigned int)time(NULL));
    char tab[3][3];
    int score[3] = {0, 0, 0};
    char joueur[2] = {'X', 'O'};
    char name[3][32] = {"Joueur 1", "Joueur 2", "Bot"};

    int m = mode();
    int d = (m == 1) ? difficulter() : 0;
    if (!pseudo(name, m)) {
        printf("Erreur lors de la saisie des noms.\n");
        return 1;
    }

    int manche = 1;
    do {
        partie(tab, joueur, score, m, d, name, manche++);
    } while (rejouer() == 1);

    printf("\nScore final -> %s : %d | %s : %d | Nuls : %d\n",
           name[0], score[0], name[1], score[1], score[2]);
    if (score[0] > score[1]) {
        printf("VICTOIRE FINALE DE %s !\n", name[0]);
    } else if (score[1] > score[0]) {
        printf("VICTOIRE FINALE DE %s !\n", name[1]);
    } else {
        printf("EGALITE FINALE !\n");
    }

    return 0;
}
