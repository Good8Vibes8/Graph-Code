#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

//Matriste herhangi bir K5 olup olmadığını kontrol eden fonksiyon
bool k5VarMi(int matris[MAX][MAX], int n){
    for (int a = 0; a < n; a++){
        for (int b = a + 1; b < n; b++){
            for (int c = b + 1; c < n; c++){
                for (int d = c + 1; d < n; d++){
                    for (int e = d + 1; e < n; e++){
                        int sum = matris[a][b] + matris[a][c] + matris[a][d] + matris[a][e]
                                + matris[b][c] + matris[b][d] + matris[b][e]
                                + matris[c][d] + matris[c][e]
                                + matris[d][e];
                        if (sum == 10){
                            return true; // K5 bulundu
                        }
                    }
                }
            }
        }
    }
    return false; //Hiç K5 yok
}

bool ikiGrupArasiK33Mu(int matris[MAX][MAX], int g1[3], int g2[3]){
   int bagSayisi = 0;
   for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
        bagSayisi += matris[g1[i]][g2[j]];
    }
   }
   return (bagSayisi == 9);
}

bool k33VarMi(int matris[MAX][MAX], int n){
    for (int d1 = 0; d1 < n; d1++){
        for (int d2 = d1 + 1; d2 < n; d2++){
            for (int d3 = d2 + 1; d3 < n; d3++){
                for (int d4 = d3 + 1; d4 < n; d4++){
                    for (int d5 = d4 + 1; d5 < n; d5++){
                        for (int d6 = d5 + 1; d6 < n; d6++){
                            int g1_0[3] = {d1, d2, d3}, g2_0[3] = {d4, d5, d6};
                            int g1_1[3] = {d1, d2, d4}, g2_1[3] = {d3, d5, d6};
                            int g1_2[3] = {d1, d2, d5}, g2_2[3] = {d3, d4, d6};
                            int g1_3[3] = {d1, d2, d6}, g2_3[3] = {d3, d4, d5};
                            int g1_4[3] = {d1, d3, d4}, g2_4[3] = {d2, d5, d6};
                            int g1_5[3] = {d1, d3, d5}, g2_5[3] = {d2, d4, d6};
                            int g1_6[3] = {d1, d3, d6}, g2_6[3] = {d2, d4, d5};
                            int g1_7[3] = {d1, d4, d5}, g2_7[3] = {d2, d3, d6};
                            int g1_8[3] = {d1, d4, d6}, g2_8[3] = {d2, d3, d5};
                            int g1_9[3] = {d1, d5, d6}, g2_9[3] = {d2, d3, d4};

                            if (ikiGrupArasiK33Mu(matris, g1_0, g2_0) ||
                                ikiGrupArasiK33Mu(matris, g1_1, g2_1) ||
                                ikiGrupArasiK33Mu(matris, g1_2, g2_2) ||
                                ikiGrupArasiK33Mu(matris, g1_3, g2_3) ||
                                ikiGrupArasiK33Mu(matris, g1_4, g2_4) ||
                                ikiGrupArasiK33Mu(matris, g1_5, g2_5) ||
                                ikiGrupArasiK33Mu(matris, g1_6, g2_6) ||
                                ikiGrupArasiK33Mu(matris, g1_7, g2_7) ||
                                ikiGrupArasiK33Mu(matris, g1_8, g2_8) ||
                                ikiGrupArasiK33Mu(matris, g1_9, g2_9)) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
int main(){
    int n;
    int matris[MAX][MAX] = {0};
    
    printf("Dugum sayisini girin: ");
    scanf("%d", &n);
    
    srand((unsigned int)time(NULL));
    for (int i = 0; i < n; i++){
        for (int j = i + 1; j < n; j++){
            int bag = rand() % 2;
            matris[i][j] = bag;
            matris[j][i] = bag;
        }
    }

    printf("\nKomsuluk Matrisi:\n");
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            printf("%d", matris[i][j]);
        }
        printf("\n");
    }

    // K5 bul, bağlantıyı kaldır ve K5 oluşturmayan yeni bağlantı ekle
    for (int a = 0; a < n; a++){
        for (int b = a + 1; b < n; b++){
            for (int c = b + 1; c < n; c++){
                for (int d = c + 1; d < n; d++){
                    for (int e = d + 1; e < n; e++){
                        int sum = matris[a][b] + matris[a][c] + matris[a][d] + matris[a][e]                                +
                                + matris[b][c] + matris[b][d] + matris[b][e]
                                + matris[c][d] + matris[c][e]
                                + matris[d][e];
                        if (sum == 10){
                            printf("\nK5 bulundu: (%d, %d, %d, %d, %d)\n", a, b, c, d, e);
                            //1. Kesişime sebep olan bağlantıyı kaldır
                            matris[a][b] = 0;
                            matris[b][a] = 0;
                            printf("Kaldirilan baglanti: (%d, %d)\n", a, b);

                            // 2. Yerine yeni K5 oluşturmayan güvenli bir bağlantı ekle
                            for (int k = 0; k < n; k++){
                                if (k != a && k != b && matris[a][k] == 0){
                                    matris[a][k] = 1;
                                    matris[k][a] = 1;
                                    
                                    if (k5VarMi(matris, n)){
                                        // Yeni bağ K5 oluşturdu, geri al
                                        matris[a][k] = 0;
                                        matris[k][a] = 0;
                                    } else {
                                        printf("Guvenli yeni baglanti eklendi: (%d, %d)\n", a, k);
                                        break; // 1 güvenli bağ bulduk, döngüden çık
                                    }
                                    
                                }
                            }
                        }   
                    }
                }
            }
        }
    }
        // K3,3 bul, bir bağlantıyı kaldır ve K5/K3,3 oluşturmayan yeni bağlantı ekle
    for (int d1 = 0; d1 < n; d1++) {
        for (int d2 = d1 + 1; d2 < n; d2++) {
            for (int d3 = d2 + 1; d3 < n; d3++) {
                for (int d4 = d3 + 1; d4 < n; d4++) {
                    for (int d5 = d4 + 1; d5 < n; d5++) {
                        for (int d6 = d5 + 1; d6 < n; d6++) {
                            int g1_listesi[10][3] = {
                                {d1, d2, d3}, {d1, d2, d4}, {d1, d2, d5}, {d1, d2, d6}, {d1, d3, d4},
                                {d1, d3, d5}, {d1, d3, d6}, {d1, d4, d5}, {d1, d4, d6}, {d1, d5, d6}
                            };
                            int g2_listesi[10][3] = {
                                {d4, d5, d6}, {d3, d5, d6}, {d3, d4, d6}, {d3, d4, d5}, {d2, d5, d6},
                                {d2, d4, d6}, {d2, d4, d5}, {d2, d3, d6}, {d2, d3, d5}, {d2, d3, d4}
                            };

                            for (int idx = 0; idx < 10; idx++) {
                                if (ikiGrupArasiK33Mu(matris, g1_listesi[idx], g2_listesi[idx])) {
                                    int u = g1_listesi[idx][0];
                                    int v = g2_listesi[idx][0];

                                    printf("\nK3,3 bulundu! Grup1: (%d, %d, %d) - Grup2: (%d, %d, %d)\n",
                                           g1_listesi[idx][0], g1_listesi[idx][1], g1_listesi[idx][2],
                                           g2_listesi[idx][0], g2_listesi[idx][1], g2_listesi[idx][2]);

                                    // 1. İki grup arasındaki bir bağlantıyı kaldır
                                    matris[u][v] = 0;
                                    matris[v][u] = 0;
                                    printf("Kaldirilan baglanti: (%d, %d)\n", u, v);

                                    // 2. Yerine K5 ve K3,3 oluşturmayan güvenli bir bağlantı ekle
                                    for (int k = 0; k < n; k++) {
                                        if (k != u && k != v && matris[u][k] == 0) {
                                            matris[u][k] = 1;
                                            matris[k][u] = 1;

                                            if (k5VarMi(matris, n) || k33VarMi(matris, n)) {
                                                // Yeni bağ K5 veya K3,3 oluşturdu, geri al
                                                matris[u][k] = 0;
                                                matris[k][u] = 0;
                                            } else {
                                                printf("Guvenli yeni baglanti eklendi: (%d, %d)\n", u, k);
                                                break;
                                            }
                                        }
                                    }
                                    break; // Bu 6'lı için eşleşme bulundu, diğer bölünmelere bakma
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    printf("\nSon Komsuluk Matrisi:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", matris[i][j]);
        }
        printf("\n");
    }
    return 0;
}

