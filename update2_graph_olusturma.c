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
        "  body { font-family: Arial, sans-serif; background: #0f172a; color: #f8fafc; margin: 0; padding: 20px; text-align: center; }\n"
        "  .kart { max-width: 860px; margin: 0 auto; background: #1e293b; border-radius: 14px; padding: 20px; box-shadow: 0 10px 30px rgba(0,0,0,0.4); }\n"
        "  .kontroller { margin: 14px 0; display: flex; justify-content: center; gap: 10px; flex-wrap: wrap; align-items: center; }\n"
        "  .duzen-bar { margin: 12px 0; display: flex; justify-content: center; gap: 8px; flex-wrap: wrap; }\n"
        "  button { background: #2563eb; color: #fff; border: none; padding: 9px 15px; border-radius: 8px; font-size: 14px; cursor: pointer; }\n"
        "  button:hover { background: #1d4ed8; }\n"
        "  button:disabled { background: #475569; cursor: not-allowed; }\n"
        "  button.aktif-mod { background: #059669; outline: 2px solid #a7f3d0; }\n"
        "  button.aksiyon { background: #7c3aed; }\n"
        "  button.aksiyon:hover { background: #6d28d9; }\n"
        "  button.ikincil { background: #334155; }\n"
        "  button.ikincil:hover { background: #475569; }\n"
        "  .bilgi { background: #0f172a; border-left: 4px solid #38bdf8; padding: 12px 16px; border-radius: 8px; text-align: left; margin-bottom: 12px; }\n"
        "  .durum-notu { font-size: 13px; color: #fde68a; min-height: 20px; margin-bottom: 8px; }\n"
        "  .lejant { display: flex; justify-content: center; gap: 20px; font-size: 14px; margin-top: 10px; color: #cbd5e1; flex-wrap: wrap; }\n"
        "  svg { background: #0b1120; border-radius: 12px; border: 1px solid #334155; max-width: 100%%; height: auto; touch-action: manipulation; }\n"
        "  .dugum-grubu { cursor: pointer; }\n"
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
        "    <span id=\"sayac\" style=\"font-weight:bold;\"></span>\n"
        "    <button id=\"ileriBtn\" onclick=\"sonrakiAdim()\">Sonraki Adim &#8594;</button>\n"
        "  </div>\n"
        "  <div class=\"duzen-bar\">\n"
        "    <button id=\"modEkle\" class=\"ikincil\" onclick=\"modSec('ekle')\">+ Kenar Ekle</button>\n"
        "    <button id=\"modSil\" class=\"ikincil\" onclick=\"modSec('sil')\">- Kenar Sil</button>\n"
        "    <button class=\"ikincil\" onclick=\"dugumEkle()\">+ Dugum Ekle</button>\n"
        "    <button class=\"aksiyon\" onclick=\"duzenliGraphiAnalizEt()\">Analiz Et ve Duzelt</button>\n"
        "    <button class=\"ikincil\" onclick=\"sifirla()\">Sifirla</button>\n"
        "    <button class=\"ikincil\" onclick=\"konumSifirla()\">Konumlari Sifirla</button>\n"
        "    <button class=\"ikincil\" onclick=\"otomatikYerlestir()\">Oto Yerlestir</button>\n"
        "  </div>\n"
        "  <div id=\"durumNotu\" class=\"durum-notu\"></div>\n"
        "  <svg id=\"sahne\" width=\"640\" height=\"460\" viewBox=\"0 0 640 460\"></svg>\n"
        "  <div class=\"lejant\">\n"
        "    <span>&#9473; Mevcut Kenar</span>\n"
        "    <span style=\"color:#f87171;\">&#9548; Kaldirilan Kenar</span>\n"
        "    <span style=\"color:#4ade80;\">&#9473; Eklenen Guvenli Kenar</span>\n"
        "    <span style=\"color:#60a5fa;\">&#9679; Dugum</span>\n"
        "  </div>\n"
        "</div>\n"
        "<script>\n"
        "const ilkAdimlar = [\n"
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
        "let adimlar = JSON.parse(JSON.stringify(ilkAdimlar));\n"
        "let aktif = 0;\n"
        "let mod = null;\n"
        "let seciliDugum = null;\n"
        "let duzenlenenGraph = null;\n"
        "\n"
        "function matrisKopyala(m) {\n"
        "  return m.map(satir => satir.slice());\n"
        "}\n"
        "\n"
        "function modSec(yeniMod) {\n"
        "  if (!duzenlenenGraph) {\n"
        "    const kaynak = adimlar[aktif];\n"
        "    duzenlenenGraph = { n: kaynak.n, matris: matrisKopyala(kaynak.matris) };\n"
        "  }\n"
        "  mod = (mod === yeniMod) ? null : yeniMod;\n"
        "  seciliDugum = null;\n"
        "  document.getElementById('modEkle').classList.toggle('aktif-mod', mod === 'ekle');\n"
        "  document.getElementById('modSil').classList.toggle('aktif-mod', mod === 'sil');\n"
        "  if (mod === 'ekle') {\n"
        "    document.getElementById('durumNotu').textContent = 'Kenar Ekleme Modu: Baglamak istediginiz 2 dugume sirayla dokunun.';\n"
        "  } else if (mod === 'sil') {\n"
        "    document.getElementById('durumNotu').textContent = 'Kenar Silme Modu: Baglantisini kaldirmak istediginiz 2 dugume sirayla dokunun.';\n"
        "  } else {\n"
        "    document.getElementById('durumNotu').textContent = '';\n"
        "  }\n"
        "  ciz();\n"
        "}\n"
        "\n"
        "function dugumEkle() {\n"
        "  if (!duzenlenenGraph) {\n"
        "    const kaynak = adimlar[aktif];\n"
        "    duzenlenenGraph = { n: kaynak.n, matris: matrisKopyala(kaynak.matris) };\n"
        "  }\n"
        "  if (duzenlenenGraph.n >= 20) {\n"
        "    document.getElementById('durumNotu').textContent = 'Gorsel duzen icin en fazla 20 dugum desteklenir.';\n"
        "    return;\n"
        "  }\n"
        "  const yeniN = duzenlenenGraph.n + 1;\n"
        "  for (let i = 0; i < duzenlenenGraph.n; i++) {\n"
        "    duzenlenenGraph.matris[i].push(0);\n"
        "  }\n"
        "  duzenlenenGraph.matris.push(new Array(yeniN).fill(0));\n"
        "  duzenlenenGraph.n = yeniN;\n"
        "  seciliDugum = null;\n"
        "  document.getElementById('durumNotu').textContent = 'Dugum ' + (yeniN - 1) + ' eklendi. Kenar ekleyip Analiz Et ve Duzelt butonuna basabilirsiniz.';\n"
        "  ciz();\n"
        "}\n"
        "\n"
        "function dugumeTiklandi(d) {\n"
        "  if (!mod) return;\n"
        "  if (!duzenlenenGraph) {\n"
        "    const kaynak = adimlar[aktif];\n"
        "    duzenlenenGraph = { n: kaynak.n, matris: matrisKopyala(kaynak.matris) };\n"
        "  }\n"
        "  if (seciliDugum === null) {\n"
        "    seciliDugum = d;\n"
        "    document.getElementById('durumNotu').textContent = '1. dugum (' + d + ') secildi. 2. dugume dokunun.';\n"
        "    ciz();\n"
        "    return;\n"
        "  }\n"
        "  if (seciliDugum === d) {\n"
        "    seciliDugum = null;\n"
        "    document.getElementById('durumNotu').textContent = 'Secim iptal edildi.';\n"
        "    ciz();\n"
        "    return;\n"
        "  }\n"
        "  const u = seciliDugum, v = d;\n"
        "  if (mod === 'ekle') {\n"
        "    duzenlenenGraph.matris[u][v] = 1;\n"
        "    duzenlenenGraph.matris[v][u] = 1;\n"
        "    document.getElementById('durumNotu').textContent = '(' + u + ', ' + v + ') kenari eklendi.';\n"
        "  } else if (mod === 'sil') {\n"
        "    duzenlenenGraph.matris[u][v] = 0;\n"
        "    duzenlenenGraph.matris[v][u] = 0;\n"
        "    document.getElementById('durumNotu').textContent = '(' + u + ', ' + v + ') kenari silindi.';\n"
        "  }\n"
        "  seciliDugum = null;\n"
        "  ciz();\n"
        "}\n"
        "\n"
        "function k5VarMiJS(m, n) {\n"
        "  for (let a = 0; a < n; a++)\n"
        "    for (let b = a + 1; b < n; b++)\n"
        "      for (let c = b + 1; c < n; c++)\n"
        "        for (let d = c + 1; d < n; d++)\n"
        "          for (let e = d + 1; e < n; e++) {\n"
        "            const sum = m[a][b]+m[a][c]+m[a][d]+m[a][e]+m[b][c]+m[b][d]+m[b][e]+m[c][d]+m[c][e]+m[d][e];\n"
        "            if (sum === 10) return true;\n"
        "          }\n"
        "  return false;\n"
        "}\n"
        "\n"
        "function ikiGrupArasiK33MuJS(m, g1, g2) {\n"
        "  let bag = 0;\n"
        "  for (let i = 0; i < 3; i++)\n"
        "    for (let j = 0; j < 3; j++)\n"
        "      bag += m[g1[i]][g2[j]];\n"
        "  return bag === 9;\n"
        "}\n"
        "\n"
        "function k33VarMiJS(m, n) {\n"
        "  for (let d1 = 0; d1 < n; d1++)\n"
        "    for (let d2 = d1 + 1; d2 < n; d2++)\n"
        "      for (let d3 = d2 + 1; d3 < n; d3++)\n"
        "        for (let d4 = d3 + 1; d4 < n; d4++)\n"
        "          for (let d5 = d4 + 1; d5 < n; d5++)\n"
        "            for (let d6 = d5 + 1; d6 < n; d6++) {\n"
        "              const g1L = [[d1,d2,d3],[d1,d2,d4],[d1,d2,d5],[d1,d2,d6],[d1,d3,d4],[d1,d3,d5],[d1,d3,d6],[d1,d4,d5],[d1,d4,d6],[d1,d5,d6]];\n"
        "              const g2L = [[d4,d5,d6],[d3,d5,d6],[d3,d4,d6],[d3,d4,d5],[d2,d5,d6],[d2,d4,d6],[d2,d4,d5],[d2,d3,d6],[d2,d3,d5],[d2,d3,d4]];\n"
        "              for (let idx = 0; idx < 10; idx++) {\n"
        "                if (ikiGrupArasiK33MuJS(m, g1L[idx], g2L[idx])) return true;\n"
        "              }\n"
        "            }\n"
        "  return false;\n"
        "}\n"
        "\n"
        "function cemberKoordinatlariJS(n) {\n"
        "  const cx = 320, cy = 230, r = 155;\n"
        "  const dugumler = [];\n"
        "  for (let i = 0; i < n; i++) {\n"
        "    const aci = (2 * Math.PI * i) / n - Math.PI / 2;\n"
        "    dugumler.push({\n"
        "      x: cx + r * Math.cos(aci),\n"
        "      y: cy + r * Math.sin(aci)\n"
        "    });\n"
        "  }\n"
        "  return dugumler;\n"
        "}\n"
        "\n"
        "function yonYonuJS(p, q, r) {\n"
        "  return (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);\n"
        "}\n"
        "\n"
        "function kesisiyorMuJS(u1, v1, u2, v2, dugumler) {\n"
        "  if (u1 === u2 || u1 === v2 || v1 === u2 || v1 === v2) return false;\n"
        "\n"
        " const a = dugumler[u1], b = dugumler[v1];\n"
        " const c = dugumler[u2], d = dugumler[v2];\n"
        "\n"
        " const y1 = yonYonuJS(a, b, c);\n"
        " const y2 = yonYonuJS(a, b, d);\n"
        " const y3 = yonYonuJS(c, d, a);\n"
        " const y4 = yonYonuJS(c, d, b);\n"
        "\n"
        "  const abAyiriyor = (y1 > 0 && y2 < 0) || (y1 < 0 && y2 > 0);\n"
        "  const cdAyiriyor = (y3 > 0 && y4 < 0) || (y3 < 0 && y4 > 0);\n"
        " return abAyiriyor && cdAyiriyor;\n"
        "}\n"
        "\n"
        "function mevcutKenarlarlaKesisiyorMuJS(adayU, adayV, m, n, dugumler) {\n"
        "  for (let i = 0; i < n; i++) {\n"
        "   for (let j = i + 1; j < n; j++) {\n"
        "      if (m[i][j] === 1 && kesisiyorMuJS(adayU, adayV, i, j, dugumler)) {\n"
        "        return true;\n"
        "      }\n"
        "    }\n"
        "  }\n"
        "  return false;\n"
        "}\n"
        "function duzenliGraphiAnalizEt() {\n"
        "  const kaynak = duzenlenenGraph ? duzenlenenGraph : { n: adimlar[aktif].n, matris: matrisKopyala(adimlar[aktif].matris) };\n"
        "  const n = kaynak.n;\n"
        "  const m = matrisKopyala(kaynak.matris);\n"
        "  const dugumler = cemberKoordinatlariJS(n);"
        "  const yeniAdimlar = [{\n"
        "    baslik: 'Kullanici Duzenlemesi - Baslangic',\n"
        "    aciklama: 'Elle duzenlenen graph uzerinde K5 ve K3,3 taramasi baslatildi.',\n"
        "    n: n, matris: matrisKopyala(m), silU: -1, silV: -1, eklU: -1, eklV: -1\n"
        "  }];\n"
        "\n"
        "  for (let a = 0; a < n; a++)\n"
        "    for (let b = a + 1; b < n; b++)\n"
        "      for (let c = b + 1; c < n; c++)\n"
        "        for (let d = c + 1; d < n; d++)\n"
        "          for (let e = d + 1; e < n; e++) {\n"
        "            const sum = m[a][b]+m[a][c]+m[a][d]+m[a][e]+m[b][c]+m[b][d]+m[b][e]+m[c][d]+m[c][e]+m[d][e];\n"
        "            if (sum === 10) {\n"
        "              m[a][b] = 0; m[b][a] = 0;\n"
        "              let eklU = -1, eklV = -1;\n"
        "              for (let k = 0; k < n; k++) {\n"
        "                if (k !== a && k !== b && m[a][k] === 0) {\n"
        "                  m[a][k] = 1; m[k][a] = 1;\n"
        "                  const yasakli = k5VarMiJS(m, n) || k33VarMiJS(m, n);"
        "                  const kesisme = mevcutKenarlarlaKesisiyorMuJS(a, k, m, n, dugumler);"
        "                  if (yasakli || kesisme) { m[a][k] = 0; m[k][a] = 0; }\n"
        "                  else { eklU = a; eklV = k; break; }\n"
        "                }\n"
        "              }\n"
        "              yeniAdimlar.push({\n"
        "                baslik: 'K5 Tespit Edildi ve Duzeltildi: (' + a + ', ' + b + ', ' + c + ', ' + d + ', ' + e + ')',\n"
        "                aciklama: eklU !== -1\n"
        "                  ? 'Kaldirilan kenar: (' + a + ', ' + b + ') [kirmizi kesikli] | Eklenen guvenli ve kesisimsiz kenar: (' + eklU + ', ' + eklV + ') [yesil].'\n"
        "                  : 'Kaldirilan kenar: (' + a + ', ' + b + ') [kirmizi kesikli] | Yeni guvenli aday bulunamadi.',\n"
        "                n: n, matris: matrisKopyala(m), silU: a, silV: b, eklU: eklU, eklV: eklV\n"
        "              });\n"
        "            }\n"
        "          }\n"
        "  // K3,3 bloğu\n"
        "  for (let d1 = 0; d1 < n; d1++)\n"
        "    for (let d2 = d1 + 1; d2 < n; d2++)\n"
        "      for (let d3 = d2 + 1; d3 < n; d3++)\n"
        "        for (let d4 = d3 + 1; d4 < n; d4++)\n"
        "          for (let d5 = d4 + 1; d5 < n; d5++)\n"
        "            for (let d6 = d5 + 1; d6 < n; d6++) {\n"
        "              const g1L = [[d1,d2,d3],[d1,d2,d4],[d1,d2,d5],[d1,d2,d6],[d1,d3,d4],[d1,d3,d5],[d1,d3,d6],[d1,d4,d5],[d1,d4,d6],[d1,d5,d6]];\n"
        "              const g2L = [[d4,d5,d6],[d3,d5,d6],[d3,d4,d6],[d3,d4,d5],[d2,d5,d6],[d2,d4,d6],[d2,d4,d5],[d2,d3,d6],[d2,d3,d5],[d2,d3,d4]];\n"
        "              for (let idx = 0; idx < 10; idx++) {\n"
        "                if (ikiGrupArasiK33MuJS(m, g1L[idx], g2L[idx])) {\n"
        "                  const u = g1L[idx][0], v = g2L[idx][0];\n"
        "                  m[u][v] = 0; m[v][u] = 0;\n"
        "                  let eklU = -1, eklV = -1;\n"
        "                  for (let k = 0; k < n; k++) {\n"
        "                    if (k !== u && k !== v && m[u][k] === 0) {\n"
        "                      m[u][k] = 1; m[k][u] = 1;\n"
        "                      const yasakli = k5VarMiJS(m, n) || k33VarMiJS(m, n);"
        "                      const kesisme = mevcutKenarlarlaKesisiyorMuJS(u, k, m, n, dugumler);"
        "                      if (yasakli || kesisme) { m[u][k] = 0; m[k][u] = 0; }\n"
        "                      else { eklU = u; eklV = k; break; }\n"
        "                    }\n"
        "                  }\n"
        "                  yeniAdimlar.push({\n"
        "                    baslik: 'K3,3 Tespit Edildi ve Duzeltildi: (' + g1L[idx].join(',') + ') - (' + g2L[idx].join(',') + ')',\n"
        "                    aciklama: eklU !== -1\n"
        "                      ? 'Kaldirilan kenar: (' + u + ', ' + v + ') [kirmizi kesikli] | Eklenen guvenli ve kesisimsiz kenar: (' + eklU + ', ' + eklV + ') [yesil].'\n"
        "                      : 'Kaldirilan kenar: (' + u + ', ' + v + ') [kirmizi kesikli] | Yeni guvenli aday bulunamadi.',\n"
        "                    n: n, matris: matrisKopyala(m), silU: u, silV: v, eklU: eklU, eklV: eklV\n"
        "                  });\n"
        "                  break;\n"
        "                }\n"
        "              }\n"
        "            }\n"
        "\n"
        "  yeniAdimlar.push({\n"
        "    baslik: 'Analiz Tamamlandi - Son Durum',\n"
        "    aciklama: 'Duzenlenen graph uzerindeki K5 ve K3,3 duzeltme adimlari tamamlandi.',\n"
        "    n: n, matris: matrisKopyala(m), silU: -1, silV: -1, eklU: -1, eklV: -1\n"
        "  });\n"
        "\n"
        "  adimlar = yeniAdimlar;\n"
        "  aktif = 0;\n"
        "  mod = null;\n"
        "  seciliDugum = null;\n"
        "  duzenlenenGraph = null;\n"
        "  ozelKonumlar = {};\n"
        "  document.getElementById('modEkle').classList.remove('aktif-mod');\n"
        "  document.getElementById('modSil').classList.remove('aktif-mod');\n"
        "  document.getElementById('durumNotu').textContent = 'Analiz bitti. Adimlari Sonraki Adim butonu veya sag ok tusu ile gezebilirsiniz.';\n"
        "  ciz();\n"
        "}\n"
        "\n"
        "function sifirla() {\n"
        "  adimlar = JSON.parse(JSON.stringify(ilkAdimlar));\n"
        "  aktif = 0;\n"
        "  mod = null;\n"
        "  seciliDugum = null;\n"
        "  duzenlenenGraph = null;\n"
        "  otoKonumlar = {};\n"
        "  ozelKonumlar = {};\n"
        "  document.getElementById('modEkle').classList.remove('aktif-mod');\n"
        "  document.getElementById('modSil').classList.remove('aktif-mod');\n"
        "  document.getElementById('durumNotu').textContent = 'C programinin ilk adimlarina donuldu.';\n"
        "  ciz();\n"
        "}\n"
        "\n"
        "let ozelKonumlar = {};\n"
        "let suruklenenDugum = -1;\n"
        "let suruklendiMi = false;\n"
        "let baslangicFare = { x: 0, y: 0 };\n"
        "let suruklemeBagli = false;\n"
        "function svgKoordinatiAl(svg, clientX, clientY) {\n"
        " const rect = svg.getBoundingClientRect();\n"
        " const vb = svg.viewBox && svg.viewBox.baseVal && svg.viewBox.baseVal.width\n"
        " ? svg.viewBox.baseVal\n"
        " : { x: 0, y: 0, width: rect.width || 640, height: rect.height || 460 };\n"
        " return {\n"
        " x: vb.x + ((clientX - rect.left) / (rect.width || 1)) * vb.width,\n"
        " y: vb.y + ((clientY - rect.top) / (rect.height || 1)) * vb.height\n"
        " };\n"
        "}\n"
        "let otoKonumlar = {};\n"
        "function otomatikYerlesimHesapla(n, matris) {\n"
        " const cx = 320, cy = 230, r = 155;\n"
        " const pos = [];\n"
        " for (let i = 0; i < n; i++) {\n"
        " const aci = (2 * Math.PI * i) / n - Math.PI / 2;\n"
        " pos.push({ x: cx + r * Math.cos(aci), y: cy + r * Math.sin(aci), vx: 0, vy: 0 });\n"
        " }\n"
        " const iter = n > 25 ? 15 : (n > 12 ? 30 : 50);\n"
        " const idealLen = n > 8 ? 85 : 120;\n"
        " for (let t = 0; t < iter; t++) {\n"
        " for (let i = 0; i < n; i++) {\n"
        " for (let j = i + 1; j < n; j++) {\n"
        " let dx = pos[j].x - pos[i].x;\n"
        " let dy = pos[j].y - pos[i].y;\n"
        " const dist = Math.hypot(dx, dy) || 0.01;\n"
        " const rep = (idealLen * idealLen) / (dist * dist);\n"
        " const fx = (dx / dist) * rep * 0.45;\n"
        " const fy = (dy / dist) * rep * 0.45;\n"
        " pos[i].vx -= fx; pos[i].vy -= fy;\n"
        " pos[j].vx += fx; pos[j].vy += fy;\n"
        " }\n"
        " }\n"
        " for (let i = 0; i < n; i++) {\n"
        " for (let j = i + 1; j < n; j++) {\n"
        " if (matris[i][j] === 1) {\n"
        " const dx = pos[j].x - pos[i].x;\n"
        " const dy = pos[j].y - pos[i].y;\n"
        " const dist = Math.hypot(dx, dy) || 0.01;\n"
        " const pull = (dist - idealLen) * 0.03;\n"
        " const fx = (dx / dist) * pull;\n"
        " const fy = (dy / dist) * pull;\n"
        " pos[i].vx += fx; pos[i].vy += fy;\n"
        " pos[j].vx -= fx; pos[j].vy -= fy;\n"
        " }\n"
        " }\n"
        " }\n"
        " for (let i = 0; i < n; i++) {\n"
        " pos[i].x = Math.max(35, Math.min(605, pos[i].x + pos[i].vx * 0.35));\n"
        " pos[i].y = Math.max(35, Math.min(425, pos[i].y + pos[i].vy * 0.35));\n"
        " pos[i].vx = 0; pos[i].vy = 0;\n"
        " }\n"
        " }\n"
        " const out = {};\n"
        " for (let i = 0; i < n; i++) out[i] = { x: pos[i].x, y: pos[i].y };\n"
        " return out;\n"
        "}\n"
        "function otomatikYerlestir() {\n"
        " const n = duzenlenenGraph ? duzenlenenGraph.n : adimlar[aktif].n;\n"
        " const matris = duzenlenenGraph ? duzenlenenGraph.matris : adimlar[aktif].matris;\n"
        " otoKonumlar = otomatikYerlesimHesapla(n, matris);\n"
        " ozelKonumlar = {};\n"
        " ciz();\n"
        "}\n"
        "function konumSifirla() { ozelKonumlar = {}; otoKonumlar = {}; ciz(); }\n"
        "function sonrakiAdim() { if (!duzenlenenGraph && aktif < adimlar.length - 1) { aktif++; ozelKonumlar = {}; ciz(); } }\n"
        "function oncekiAdim() { if (!duzenlenenGraph && aktif > 0) { aktif--; ozelKonumlar = {}; ciz(); } }\n"
        "function ciz() {\n"
        " const sahneVerisi = duzenlenenGraph\n"
        " ? { baslik: 'Duzenleme Modu - Aktif Graph', aciklama: 'Dugum ve kenarlari guncelledikten sonra Analiz Et ve Duzelt butonuna basin.', n: duzenlenenGraph.n, matris: duzenlenenGraph.matris, silU: -1, silV: -1, eklU: -1, eklV: -1 }\n"
        " : adimlar[aktif];\n"
        " const svg = document.getElementById('sahne');\n"
        " document.getElementById('adimBaslik').textContent = sahneVerisi.baslik;\n"
        " document.getElementById('adimAciklama').textContent = sahneVerisi.aciklama;\n"
        " document.getElementById('sayac').textContent = duzenlenenGraph\n"
        " ? 'Duzenleme (' + sahneVerisi.n + ' dugum)'\n"
        " : 'Adim ' + (aktif + 1) + ' / ' + adimlar.length;\n"
        " document.getElementById('geriBtn').disabled = !!duzenlenenGraph || (aktif === 0);\n"
        " document.getElementById('ileriBtn').disabled = !!duzenlenenGraph || (aktif === adimlar.length - 1);\n"
        " const dugumR = sahneVerisi.n > 6 ? Math.max(11, Math.round(22 * (6 / sahneVerisi.n))) : 22;\n"
        " const yaziBoyutu = sahneVerisi.n > 6 ? Math.max(10, Math.round(dugumR * 0.7)) : 15;\n"
        " const cx = 320, cy = 230, r = 155;\n"
        " const dugumler = [];\n"
        " for (let i = 0; i < sahneVerisi.n; i++) {\n"
        " if (ozelKonumlar[i]) {\n"
        " dugumler.push({ x: ozelKonumlar[i].x, y: ozelKonumlar[i].y });\n"
        " } else if (otoKonumlar[i]) {dugumler.push({ x: otoKonumlar[i].x, y: otoKonumlar[i].y }); }\n"
        " const aci = (2 * Math.PI * i) / sahneVerisi.n - Math.PI / 2;\n"
        " dugumler.push({ x: cx + r * Math.cos(aci), y: cy + r * Math.sin(aci) });\n"
        " }\n"
        " }\n"
        " let html = '';\n"
        " for (let i = 0; i < sahneVerisi.n; i++) {\n"
        " for (let j = i + 1; j < sahneVerisi.n; j++) {\n"
        " const eklendi = ((i === sahneVerisi.eklU && j === sahneVerisi.eklV) || (i === sahneVerisi.eklV && j === sahneVerisi.eklU));\n"
        " if (sahneVerisi.matris[i][j] === 1) {\n"
        " const renk = eklendi ? '#4ade80' : '#94a3b8';\n"
        " const bazKalinlik = sahneVerisi.n > 6 ? '1.5' : '2';\n"
        " const kalinlik = eklendi ? '4' : bazKalinlik;\n"
        " html += `<line x1=\"${dugumler[i].x}\" y1=\"${dugumler[i].y}\" x2=\"${dugumler[j].x}\" y2=\"${dugumler[j].y}\" stroke=\"${renk}\" stroke-width=\"${kalinlik}\" />`;\n"
        " }\n"
        " }\n"
        " }\n"
        " if (sahneVerisi.silU >= 0 && sahneVerisi.silV >= 0) {\n"
        " const p1 = dugumler[sahneVerisi.silU], p2 = dugumler[sahneVerisi.silV];\n"
        " html += `<line x1=\"${p1.x}\" y1=\"${p1.y}\" x2=\"${p2.x}\" y2=\"${p2.y}\" stroke=\"#f87171\" stroke-width=\"3\" stroke-dasharray=\"7,6\" />`;\n"
        " }\n"
        " for (let i = 0; i < sahneVerisi.n; i++) {\n"
        " const secili = (seciliDugum === i);\n"
        " const dolgu = secili ? '#f59e0b' : '#2563eb';\n"
        " const kenarRengi = secili ? '#fef08a' : '#bfdbfe';\n"
        " html += `<g class=\"dugum-grubu\" data-dugum=\"${i}\" style=\"cursor:grab\">`;\n"
        " html += `<circle cx=\"${dugumler[i].x}\" cy=\"${dugumler[i].y}\" r=\"${dugumR}\" fill=\"${dolgu}\" stroke=\"${kenarRengi}\" stroke-width=\"3\" />`;\n"
        " html += `<text x=\"${dugumler[i].x}\" y=\"${dugumler[i].y + 5}\" text-anchor=\"middle\" fill=\"#ffffff\" font-size=\"${yaziBoyutu}\" font-weight=\"bold\">${i}</text>`;\n"
        " html += `</g>`;\n"
        " }\n"
        " svg.innerHTML = html;\n"
        " if (!suruklemeBagli) {\n"
        " svg.addEventListener('pointerdown', (e) => {\n"
        " const grup = e.target.closest('.dugum-grubu');\n"
        " if (!grup) return;\n"
        " suruklenenDugum = Number(grup.dataset.dugum);\n"
        " suruklendiMi = false;\n"
        " baslangicFare = { x: e.clientX, y: e.clientY };\n"
        " svg.setPointerCapture && svg.setPointerCapture(e.pointerId);\n"
        " });\n"
        " window.addEventListener('pointermove', (e) => {\n"
        " if (suruklenenDugum < 0) return;\n"
        " const dx = e.clientX - baslangicFare.x;\n"
        " const dy = e.clientY - baslangicFare.y;\n"
        " if (Math.hypot(dx, dy) > 5) suruklendiMi = true;\n"
        " if (!suruklendiMi) return;\n"
        " const pt = svgKoordinatiAl(svg, e.clientX, e.clientY);\n"
        " ozelKonumlar[suruklenenDugum] = { x: pt.x, y: pt.y };\n"
        " ciz();\n"
        " });\n"
        " window.addEventListener('pointerup', () => {\n"
        " if (suruklenenDugum < 0) return;\n"
        " const birakilan = suruklenenDugum;\n"
        " const hareketEtti = suruklendiMi;\n"
        " suruklenenDugum = -1;\n"
        " suruklendiMi = false;\n"
        " if (!hareketEtti && typeof dugumeTiklandi === 'function') {\n"
        " dugumeTiklandi(birakilan);\n"
        " }\n"
        " });\n"
        " suruklemeBagli = true;\n"
        " }\n"
        "}\n"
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

#ifndef PI
#endif

typedef struct {
    double x;
    double y;
} Nokta;

// i. dugumun cember uzerindeki (x, y) koordinatini hesaplar
void koordinatlariHesapla(int n, Nokta koordinatlar[]) {
    double cx = 320.0;
    double cy = 230.0;
    double r  = 155.0;

    for (int i = 0; i < n; i++) {
        double aci = (2.0 * PI * i) / (double)n - (PI / 2.0);
        koordinatlar[i].x = cx + r * cos(aci);
        koordinatlar[i].y = cy + r * sin(aci);
    }
}

// p -> q -> r kirilmasinin yonunu verir:
// > 0: bir yone donus, < 0: ters yone donus, 0: dogrusal
static double yonYonu(Nokta p, Nokta q, Nokta r) {
    return (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
}

// (u1, v1) ve (u2, v2) kenarlari birbirini kesiyor mu kontrol eder
int kesisiyorMu(int u1, int v1, int u2, int v2, const Nokta koordinatlar[]) {
    // Ortak dugumu olan kenarlar uc noktada birlesir; capraz kesisim sayilmaz
    if (u1 == u2 || u1 == v2 || v1 == u2 || v1 == v2) {
        return 0;
    }

    Nokta a = koordinatlar[u1];
    Nokta b = koordinatlar[v1];
    Nokta c = koordinatlar[u2];
    Nokta d = koordinatlar[v2];

    double y1 = yonYonu(a, b, c);
    double y2 = yonYonu(a, b, d);
    double y3 = yonYonu(c, d, a);
    double y4 = yonYonu(c, d, b);

    // a-b dogrusunun iki tarafinda c ve d varsa VE c-d dogrusunun iki tarafinda a ve b varsa kesisirler
    int abAyiriyor = ((y1 > 0.0 && y2 < 0.0) || (y1 < 0.0 && y2 > 0.0));
    int cdAyiriyor = ((y3 > 0.0 && y4 < 0.0) || (y3 < 0.0 && y4 > 0.0));

    return (abAyiriyor && cdAyiriyor) ? 1 : 0;
}

int mevcutKenarlarlaKesisiyorMu(int aday_u, int aday_v, int matris[MAX][MAX], int n, const Nokta koordinatlar[]) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (matris[i][j] == 1) {
                if (kesisiyorMu(aday_u, aday_v, i, j, koordinatlar)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int main(){
    int n;
    int matris[MAX][MAX] = {0};

    printf("Dugum sayisini girin: ");
    scanf("%d", &n);
    Nokta koordinatlar[MAX];
    koordinatlariHesapla(n, koordinatlar);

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

                            // 2. Yerine K5, K3,3 oluşturmayan VE kesişime yol açmayan bir bağlantı ekle
                            for (int k = 0; k < n; k++){
                                if (k != a && k != b && matris[a][k] == 0){
                                    matris[a][k] = 1;
                                    matris[k][a] = 1;
                                    
                                    int yasakliVar = k5VarMi(matris, n) || k33VarMi(matris, n);
                                    int kesismeVar = mevcutKenarlarlaKesisiyorMu(a, k, matris, n, koordinatlar);

                                    if (yasakliVar || kesismeVar){
                                        matris[a][k] = 0;
                                        matris[k][a] = 0;
                                    } else {
                                        eklendi_u = a;
                                        eklendi_v = k;
                                        printf("Guvenli ve kesisimsiz yeni baglanti eklendi: (%d, %d)\n", a, k);
                                        break;
                                    }
                                }
                            }

                            // (adimKaydet ve aciklama kisimlari aynen kalir)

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

                                    // 2. Yerine K5 ve K3,3 oluşturmayan VE mevcut kenarlarla kesişmeyen bir bağlantı ekle
                                    for (int k = 0; k < n; k++) {
                                        if (k != u && k != v && matris[u][k] == 0) {
                                            matris[u][k] = 1;
                                            matris[k][u] = 1;

                                            int yasakliVar = k5VarMi(matris, n) || k33VarMi(matris, n);
                                            int kesismeVar = mevcutKenarlarlaKesisiyorMu(u, k, matris, n, koordinatlar);

                                            if (yasakliVar || kesismeVar) {
                                                matris[u][k] = 0;
                                                matris[k][u] = 0;
                                            } else {
                                                eklendi_u = u;
                                                eklendi_v = k;
                                                printf("Guvenli ve kesisimsiz yeni baglanti eklendi: (%d, %d)\n", u, k);
                                                break;
                                            }
                                        }
                                    }

                                    //  (adimKaydet ve break kisimlari aynen kalir)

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
