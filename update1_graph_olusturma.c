#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 100
#define MAX_ADIM 120
#define PI 3.14159265358979323846

typedef struct {
    char baslik[160];
    char aciklama[320];
    int n;
    int matris[MAX][MAX];
    int silinen_u;
    int silinen_v;
    int eklenen_u;
    int eklenen_v;
} Adim;

Adim adimlar[MAX_ADIM];
int adim_sayisi = 0;

void adimKaydet(const char *baslik, const char *aciklama, int matris[MAX][MAX],
                int n, int sil_u, int sil_v, int ekl_u, int ekl_v) {
    if (adim_sayisi >= MAX_ADIM) return;
    Adim *a = &adimlar[adim_sayisi++];
    snprintf(a->baslik, sizeof(a->baslik), "%s", baslik);
    snprintf(a->aciklama, sizeof(a->aciklama), "%s", aciklama);
    a->n = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a->matris[i][j] = matris[i][j];
        }
    }
    a->silinen_u = sil_u;
    a->silinen_v = sil_v;
    a->eklenen_u = ekl_u;
    a->eklenen_v = ekl_v;
}

void htmlDosyasiOlustur(const char *dosya_adi) {
    FILE *fp = fopen(dosya_adi, "w");
    if (!fp) {
        printf("\nHTML dosyasi olusturulamadi!\n");
        return;
    }

    fprintf(fp,
        "<!DOCTYPE html>\n"
        "<html lang=\"tr\">\n"
        "<head>\n"
        "<meta charset=\"UTF-8\">\n"
        "<title>Graph K5 &amp; K3,3 Gorsel Analiz</title>\n"
        "<style>\n"
        "  body { font-family: Arial, sans-serif; background: #0f172a; color: #f8fafc; margin: 0; padding: 24px; text-align: center; }\n"
        "  .kart { max-width: 820px; margin: 0 auto; background: #1e293b; border-radius: 14px; padding: 20px; box-shadow: 0 10px 30px rgba(0,0,0,0.4); }\n"
        "  .kontroller { margin: 16px 0; display: flex; justify-content: center; gap: 12px; flex-wrap: wrap; }\n"
        "  button { background: #2563eb; color: #fff; border: none; padding: 10px 18px; border-radius: 8px; font-size: 15px; cursor: pointer; }\n"
        "  button:hover { background: #1d4ed8; }\n"
        "  button:disabled { background: #475569; cursor: not-allowed; }\n"
        "  .bilgi { background: #0f172a; border-left: 4px solid #38bdf8; padding: 12px 16px; border-radius: 8px; text-align: left; margin-bottom: 14px; }\n"
        "  .lejant { display: flex; justify-content: center; gap: 20px; font-size: 14px; margin-top: 10px; color: #cbd5e1; flex-wrap: wrap; }\n"
        "  svg { background: #0b1120; border-radius: 12px; border: 1px solid #334155; max-width: 100%%; height: auto; }\n"
        "</style>\n"
        "</head>\n"
        "<body>\n"
        "<div class=\"kart\">\n"
        "  <h2>Graph K5 ve K3,3 Tespit ve Guvenli Duzeltme</h2>\n"
        "  <div class=\"bilgi\">\n"
        "    <div id=\"adimBaslik\" style=\"font-weight:bold; font-size:16px; color:#7dd3fc;\"></div>\n"
        "    <div id=\"adimAciklama\" style=\"margin-top:6px; line-height:1.45;\"></div>\n"
        "  </div>\n"
        "  <div class=\"kontroller\">\n"
        "    <button id=\"geriBtn\" onclick=\"oncekiAdim()\">&#8592; Onceki Adim</button>\n"
        "    <span id=\"sayac\" style=\"align-self:center; font-weight:bold;\"></span>\n"
        "    <button id=\"ileriBtn\" onclick=\"sonrakiAdim()\">Sonraki Adim &#8594;</button>\n"
        "  </div>\n"
        "  <svg id=\"sahne\" width=\"640\" height=\"460\" viewBox=\"0 0 640 460\"></svg>\n"
        "  <div class=\"lejant\">\n"
        "    <span>&#9473; Mevcut Kenar</span>\n"
        "    <span style=\"color:#f87171;\">&#9548; Kaldirilan Kenar</span>\n"
        "    <span style=\"color:#4ade80;\">&#9473; Eklenen Guvenli Kenar</span>\n"
        "    <span style=\"color:#60a5fa;\">&#9679; Dugum</span>\n"
        "  </div>\n"
        "</div>\n"
        "<script>\n"
        "const adimlar = [\n"
    );

    for (int s = 0; s < adim_sayisi; s++) {
        Adim *a = &adimlar[s];
        fprintf(fp, "  { baslik: \"%s\", aciklama: \"%s\", n: %d, silU: %d, silV: %d, eklU: %d, eklV: %d, matris: [",
                a->baslik, a->aciklama, a->n, a->silinen_u, a->silinen_v, a->eklenen_u, a->eklenen_v);
        for (int i = 0; i < a->n; i++) {
            fprintf(fp, "[");
            for (int j = 0; j < a->n; j++) {
                fprintf(fp, "%d%s", a->matris[i][j], (j < a->n - 1) ? "," : "");
            }
            fprintf(fp, "]%s", (i < a->n - 1) ? "," : "");
        }
        fprintf(fp, "] }%s\n", (s < adim_sayisi - 1) ? "," : "");
    }

    fprintf(fp,
        "];\n"
        "let aktif = 0;\n"
        "function ciz() {\n"
        "  const adim = adimlar[aktif];\n"
        "  const svg = document.getElementById('sahne');\n"
        "  document.getElementById('adimBaslik').textContent = adim.baslik;\n"
        "  document.getElementById('adimAciklama').textContent = adim.aciklama;\n"
        "  document.getElementById('sayac').textContent = 'Adim ' + (aktif + 1) + ' / ' + adimlar.length;\n"
        "  document.getElementById('geriBtn').disabled = (aktif === 0);\n"
        "  document.getElementById('ileriBtn').disabled = (aktif === adimlar.length - 1);\n"
        "  const cx = 320, cy = 230, r = 155;\n"
        "  const dugumler = [];\n"
        "  for (let i = 0; i < adim.n; i++) {\n"
        "    const aci = (2 * Math.PI * i) / adim.n - Math.PI / 2;\n"
        "    dugumler.push({ x: cx + r * Math.cos(aci), y: cy + r * Math.sin(aci) });\n"
        "  }\n"
        "  let html = '';\n"
        "  for (let i = 0; i < adim.n; i++) {\n"
        "    for (let j = i + 1; j < adim.n; j++) {\n"
        "      const eklendi = ((i === adim.eklU && j === adim.eklV) || (i === adim.eklV && j === adim.eklU));\n"
        "      if (adim.matris[i][j] === 1) {\n"
        "        const renk = eklendi ? '#4ade80' : '#94a3b8';\n"
        "        const kalinlik = eklendi ? '4' : '2';\n"
        "        html += `<line x1=\"${dugumler[i].x}\" y1=\"${dugumler[i].y}\" x2=\"${dugumler[j].x}\" y2=\"${dugumler[j].y}\" stroke=\"${renk}\" stroke-width=\"${kalinlik}\" />`;\n"
        "      }\n"
        "    }\n"
        "  }\n"
        "  if (adim.silU >= 0 && adim.silV >= 0) {\n"
        "    const p1 = dugumler[adim.silU], p2 = dugumler[adim.silV];\n"
        "    html += `<line x1=\"${p1.x}\" y1=\"${p1.y}\" x2=\"${p2.x}\" y2=\"${p2.y}\" stroke=\"#f87171\" stroke-width=\"3\" stroke-dasharray=\"7,6\" />`;\n"
        "  }\n"
        "  for (let i = 0; i < adim.n; i++) {\n"
        "    html += `<circle cx=\"${dugumler[i].x}\" cy=\"${dugumler[i].y}\" r=\"22\" fill=\"#2563eb\" stroke=\"#bfdbfe\" stroke-width=\"2.5\" />`;\n"
        "    html += `<text x=\"${dugumler[i].x}\" y=\"${dugumler[i].y + 5}\" text-anchor=\"middle\" fill=\"#ffffff\" font-size=\"15\" font-weight=\"bold\">${i}</text>`;\n"
        "  }\n"
        "  svg.innerHTML = html;\n"
        "}\n"
        "function sonrakiAdim() { if (aktif < adimlar.length - 1) { aktif++; ciz(); } }\n"
        "function oncekiAdim() { if (aktif > 0) { aktif--; ciz(); } }\n"
        "document.addEventListener('keydown', (e) => {\n"
        "  if (e.key === 'ArrowRight' || e.key === 'Enter') sonrakiAdim();\n"
        "  else if (e.key === 'ArrowLeft') oncekiAdim();\n"
        "});\n"
        "ciz();\n"
        "</script>\n"
        "</body>\n"
        "</html>\n"
    );

    fclose(fp);
    printf("\nGorsel cikti olusturuldu: %s\n", dosya_adi);
}

// Matriste herhangi bir K5 olup olmadığını kontrol eden fonksiyon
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
    return false; // Hiç K5 yok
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

    adimKaydet("Baslangic Graph'i",
               "Rastgele olusturulan baslangic baglantilari gosteriliyor.",
               matris, n, -1, -1, -1, -1);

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
                        int sum = matris[a][b] + matris[a][c] + matris[a][d] + matris[a][e]
                                + matris[b][c] + matris[b][d] + matris[b][e]
                                + matris[c][d] + matris[c][e]
                                + matris[d][e];
                        if (sum == 10){
                            printf("\nK5 bulundu: (%d, %d, %d, %d, %d)\n", a, b, c, d, e);

                            // 1. Kesişime sebep olan bağlantıyı kaldır
                            matris[a][b] = 0;
                            matris[b][a] = 0;
                            printf("Kaldirilan baglanti: (%d, %d)\n", a, b);

                            int eklendi_u = -1, eklendi_v = -1;

                            // 2. Yerine yeni K5 oluşturmayan güvenli bir bağlantı ekle
                            for (int k = 0; k < n; k++){
                                if (k != a && k != b && matris[a][k] == 0){
                                    matris[a][k] = 1;
                                    matris[k][a] = 1;
                                    if (k5VarMi(matris, n)){
                                        matris[a][k] = 0;
                                        matris[k][a] = 0;
                                    } else {
                                        eklendi_u = a;
                                        eklendi_v = k;
                                        printf("Guvenli yeni baglanti eklendi: (%d, %d)\n", a, k);
                                        break;
                                    }
                                }
                            }

                            char baslik[160], aciklama[320];
                            snprintf(baslik, sizeof(baslik),
                                     "K5 Tespit Edildi ve Duzeltildi: (%d, %d, %d, %d, %d)",
                                     a, b, c, d, e);
                            if (eklendi_u != -1) {
                                snprintf(aciklama, sizeof(aciklama),
                                         "K5 yapisi bozuldu. Kaldirilan kenar: (%d, %d) [kirmizi kesikli] | Eklenen guvenli kenar: (%d, %d) [yesil].",
                                         a, b, eklendi_u, eklendi_v);
                            } else {
                                snprintf(aciklama, sizeof(aciklama),
                                         "K5 yapisi bozuldu. Kaldirilan kenar: (%d, %d) [kirmizi kesikli] | Yeni guvenli aday bulunamadi.",
                                         a, b);
                            }
                            adimKaydet(baslik, aciklama, matris, n, a, b, eklendi_u, eklendi_v);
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

                                    int eklendi_u = -1, eklendi_v = -1;

                                    // 2. Yerine K5 ve K3,3 oluşturmayan güvenli bir bağlantı ekle
                                    for (int k = 0; k < n; k++) {
                                        if (k != u && k != v && matris[u][k] == 0) {
                                            matris[u][k] = 1;
                                            matris[k][u] = 1;

                                            if (k5VarMi(matris, n) || k33VarMi(matris, n)) {
                                                matris[u][k] = 0;
                                                matris[k][u] = 0;
                                            } else {
                                                eklendi_u = u;
                                                eklendi_v = k;
                                                printf("Guvenli yeni baglanti eklendi: (%d, %d)\n", u, k);
                                                break;
                                            }
                                        }
                                    }

                                    char baslik[160], aciklama[320];
                                    snprintf(baslik, sizeof(baslik),
                                             "K3,3 Tespit Edildi ve Duzeltildi: (%d,%d,%d) - (%d,%d,%d)",
                                             g1_listesi[idx][0], g1_listesi[idx][1], g1_listesi[idx][2],
                                             g2_listesi[idx][0], g2_listesi[idx][1], g2_listesi[idx][2]);
                                    if (eklendi_u != -1) {
                                        snprintf(aciklama, sizeof(aciklama),
                                                 "K3,3 baglantisi kirildi. Kaldirilan kenar: (%d, %d) [kirmizi kesikli] | Eklenen guvenli kenar: (%d, %d) [yesil].",
                                                 u, v, eklendi_u, eklendi_v);
                                    } else {
                                        snprintf(aciklama, sizeof(aciklama),
                                                 "K3,3 baglantisi kirildi. Kaldirilan kenar: (%d, %d) [kirmizi kesikli] | Yeni guvenli aday bulunamadi.",
                                                 u, v);
                                    }
                                    adimKaydet(baslik, aciklama, matris, n, u, v, eklendi_u, eklendi_v);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    adimKaydet("Son Graph Durumu",
               "Tum K5 ve K3,3 duzeltmeleri tamamlandiktan sonraki guncel graph.",
               matris, n, -1, -1, -1, -1);

    htmlDosyasiOlustur("graf_gorsel.html");

    printf("\nSon Komsuluk Matrisi:\n");
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            printf("%d ", matris[i][j]);
        }
        printf("\n");
    }

    return 0;
}
