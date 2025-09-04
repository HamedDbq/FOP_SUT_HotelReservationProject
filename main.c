#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 500

typedef struct {
    int shomare;
    int tabaghe;
    int gheymat;
    char tarikh[20];
    char vaziyat[10];
} Otagh;

// تابع‌ها
void namayesh_menu_asli();
void menu_moshtari();
void menu_admin();
int barresi_ramz_admin();
void rezerv_otagh();
void laghv_rezerv();
void namayesh_reservations();
int load_rooms(Otagh rooms[], int max_size);
void namayesh_otaghha(Otagh rooms[], int tedad);
void filter_otaghha();
void filter_by_price();
void filter_by_date();

int main() {
    namayesh_menu_asli();
    return 0;
}

void namayesh_menu_asli() {
    int entekhab;
    do {
        printf("\n====== Systeeme Razerv Hotel ======\n");
        printf("1. Vorood Moshtari\n");
        printf("2. Vorood Admin\n");
        printf("0. Khorooj\n");
        printf("Entekhab shoma: ");
        scanf("%d", &entekhab);
        while ((getchar()) != '\n');

        switch (entekhab) {
            case 1: menu_moshtari(); break;
            case 2: if (barresi_ramz_admin()) menu_admin(); break;
            case 0: printf("Khorooj az barname...\n"); break;
            default: printf("Gozineye na-mo'tabar.\n");
        }
    } while (entekhab != 0);
}

void menu_moshtari() {
    int gozine;
    do {
        printf("\n--- Menuye Moshtari ---\n");
        printf("1. Namayesh Otagh-ha\n");
        printf("2. Rezerv Otagh\n");
        printf("3. Filter Pishrafteh Otagh-ha\n");
        printf("0. Bazgasht be menu asli\n");
        printf("Entekhab shoma: ");
        scanf("%d", &gozine);
        while ((getchar()) != '\n');

        switch (gozine) {
            case 1: {
                Otagh rooms[MAX_ROOMS];
                int tedad = load_rooms(rooms, MAX_ROOMS);
                if (tedad > 0) namayesh_otaghha(rooms, tedad);
                else printf("Hich otaghi peyda nashod ya khata.\n");
                break;
            }
            case 2: rezerv_otagh(); break;
            case 3: filter_otaghha(); break;
            case 0: return;
            default: printf("Gozineye na-mo'tabar.\n");
        }
    } while (gozine != 0);
}

void menu_admin() {
    int gozine;
    do {
        printf("\n--- Menuye Admin ---\n");
        printf("1. Namayesh Rezervha\n");
        printf("2. Laghv Rezerv\n");
        printf("0. Bazgasht be menu asli\n");
        printf("Entekhab shoma: ");
        scanf("%d", &gozine);
        while ((getchar()) != '\n');

        switch (gozine) {
            case 1: namayesh_reservations(); break;
            case 2: laghv_rezerv(); break;
            case 0: return;
            default: printf("Gozineye na-mo'tabar.\n");
        }
    } while (gozine != 0);
}

int barresi_ramz_admin() {
    FILE *file = fopen("admin_pass.txt", "r");
    if (!file) return 0;

    char ramz[50];
    fgets(ramz, sizeof(ramz), file);
    ramz[strcspn(ramz, "\n")] = 0;
    fclose(file);

    char varedi[50];
    printf("Ramz ra vared konid: ");
    scanf("%s", varedi);

    return strcmp(ramz, varedi) == 0;
}

int load_rooms(Otagh rooms[], int max_size) {
    FILE *file = fopen("rooms.txt", "r");
    if (!file) return 0;

    int count = 0;
    while (count < max_size) {
        int shomare, tabaghe, gheymat;
        char tarikh[20], vaziyat[10];

        if (fscanf(file, "%d,%d,%d,%[^,],%s", &shomare, &tabaghe, &gheymat, tarikh, vaziyat) != 5) break;

        int y, m, d;
        if (sscanf(tarikh, "%d-%d-%d", &y, &m, &d) != 3 || y != 1404 || m != 2 || d < 1 || d > 7) continue;
        if (!((shomare >= 101 && shomare <= 106) || (shomare >= 201 && shomare <= 206) || (shomare >= 301 && shomare <= 306))) continue;

        rooms[count++] = (Otagh){shomare, tabaghe, gheymat, "", ""};
        strcpy(rooms[count - 1].tarikh, tarikh);
        strcpy(rooms[count - 1].vaziyat, vaziyat);
    }

    fclose(file);
    return count;
}

void namayesh_otaghha(Otagh rooms[], int tedad) {
    printf("\n%-8s %-8s %-12s %-12s %-10s\n", "Otagh#", "Tabaghe", "Gheymat", "Tarikh", "Vaziyat");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < tedad; i++) {
        printf("%-8d %-8d %-12d %-12s %-10s\n", rooms[i].shomare, rooms[i].tabaghe, rooms[i].gheymat, rooms[i].tarikh, rooms[i].vaziyat);
    }
}

void rezerv_otagh() {
    int shomare_otagh, y, m, d;
    char tarikh[20], nam[50], tamas[20];

    printf("Shomare otagh ra vared konid: ");
    scanf("%d", &shomare_otagh);

    if (!((shomare_otagh >= 101 && shomare_otagh <= 106) ||
          (shomare_otagh >= 201 && shomare_otagh <= 206) ||
          (shomare_otagh >= 301 && shomare_otagh <= 306))) {
        printf("❌ Shomare otagh mojaz nist.\n");
        return;
    }

    printf("Tarikh ra vared konid (masalan 1404-02-01): ");
    if (scanf("%d-%d-%d", &y, &m, &d) != 3 || y != 1404 || m != 2 || d < 1 || d > 7) {
        printf("❌ Tarikh na-sahih.\n");
        return;
    }
    sprintf(tarikh, "%04d-%02d-%02d", y, m, d);

    printf("Nam khod ra vared konid: ");
    scanf("%s", nam);
    printf("Shomare tamas ra vared konid: ");
    scanf("%s", tamas);

    FILE *check = fopen("bookings.txt", "r");
    char line[200];
    if (check) {
        while (fgets(line, sizeof(line), check)) {
            int o; char t[20];
            sscanf(line, "%d,%[^,]", &o, t);
            if (o == shomare_otagh && strcmp(t, tarikh) == 0) {
                printf("❌ In otagh ghablan rezerv shode.\n");
                fclose(check);
                return;
            }
        }
        fclose(check);
    }

    char code[20];
    sprintf(code, "RES%d", rand() % 9000 + 1000);

    FILE *save = fopen("bookings.txt", "a");
    fprintf(save, "%d,%s,%s,%s,%s\n", shomare_otagh, tarikh, nam, tamas, code);
    fclose(save);

    printf("✅ Rezerv anjam shod! Shomare rezerv: %s\n", code);
}

void namayesh_reservations() {
    FILE *file = fopen("bookings.txt", "r");
    if (!file) return;

    char line[200];
    printf("\n%-8s %-20s %-10s %-20s %-10s\n", "Otagh#", "Tarikh", "Nam", "Shomare Tamasa", "Shomare Rezerv");
    printf("--------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {
        int o;
        char t[20], n[50], s[20], r[20];
        sscanf(line, "%d,%[^,],%[^,],%[^,],%s", &o, t, n, s, r);
        printf("%-8d %-20s %-10s %-20s %-10s\n", o, t, n, s, r);
    }

    fclose(file);
}

void laghv_rezerv() {
    char shomare_rezerv[20];
    printf("Shomare rezerv ra vared konid: ");
    scanf("%s", shomare_rezerv);

    FILE *file = fopen("bookings.txt", "r");
    FILE *temp = fopen("temp_bookings.txt", "w");
    if (!file || !temp) {
        printf("Khata dar dastresi be file-ha.\n");
        return;
    }

    int found = 0, shomare_otagh;
    char tarikh[20], nam[50], tamas[20], code[20], line[256];

    // مرحله ۱: حذف رزرو از bookings.txt
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d,%[^,],%[^,],%[^,],%s", &shomare_otagh, tarikh, nam, tamas, code);
        if (strcmp(shomare_rezerv, code) == 0) {
            found = 1;
            continue; // این خط حذف میشه
        }
        fputs(line, temp);
    }

    fclose(file);
    fclose(temp);

    if (!found) {
        remove("temp_bookings.txt");
        printf("❌ Shomare rezerv peyda nashod.\n");
        return;
    }

    remove("bookings.txt");
    rename("temp_bookings.txt", "bookings.txt");

    // مرحله ۲: تغییر وضعیت اتاق در rooms.txt به "khaali"
    FILE *rooms = fopen("rooms.txt", "r");
    FILE *temp_rooms = fopen("temp_rooms.txt", "w");

    while (fgets(line, sizeof(line), rooms)) {
        int otagh, tabaghe, gheymat;
        char date[20], vaziyat[10];
        sscanf(line, "%d,%d,%d,%[^,],%s", &otagh, &tabaghe, &gheymat, date, vaziyat);

        if (otagh == shomare_otagh && strcmp(date, tarikh) == 0) {
            strcpy(vaziyat, "khaali");
        }

        fprintf(temp_rooms, "%d,%d,%d,%s,%s\n", otagh, tabaghe, gheymat, date, vaziyat);
    }

    fclose(rooms);
    fclose(temp_rooms);
    remove("rooms.txt");
    rename("temp_rooms.txt", "rooms.txt");

    printf("✅ Rezerv ba movafaghiat laghv shod.\n");
}


// ------------------ فیلتر پیشرفته ------------------
void filter_otaghha() {
    int g;
    printf("\n--- Filter Pishrafteh ---\n");
    printf("1. Bar asas gheymat\n");
    printf("2. Bar asas tarikh\n");
    printf("0. Bazgasht\n");
    printf("Entekhab shoma: ");
    scanf("%d", &g);

    if (g == 1) filter_by_price();
    else if (g == 2) filter_by_date();
    else printf("Bazgasht...\n");
}

void filter_by_price() {
    int max;
    printf("Haddaksar gheymat ra vared konid: ");
    scanf("%d", &max);

    Otagh rooms[MAX_ROOMS], filt[MAX_ROOMS];
    int t = load_rooms(rooms, MAX_ROOMS), f = 0;

    for (int i = 0; i < t; i++) {
        if (rooms[i].gheymat <= max && strcmp(rooms[i].vaziyat, "khaali") == 0)
            filt[f++] = rooms[i];
    }

    for (int i = 0; i < f - 1; i++) {
        for (int j = i + 1; j < f; j++) {
            if (filt[i].gheymat > filt[j].gheymat) {
                Otagh tmp = filt[i];
                filt[i] = filt[j];
                filt[j] = tmp;
            }
        }
    }

    if (f == 0) printf("Hich otagh ba in sharayet nist.\n");
    else namayesh_otaghha(filt, f);
}

void filter_by_date() {
    int y, m, d;
    printf("Tarikh ra vared konid (1404-02-01): ");
    if (scanf("%d-%d-%d", &y, &m, &d) != 3 || y != 1404 || m != 2 || d < 1 || d > 7) {
        printf("Tarikh na-sahih.\n");
        return;
    }

    char t[20];
    sprintf(t, "%04d-%02d-%02d", y, m, d);

    Otagh rooms[MAX_ROOMS], filt[MAX_ROOMS];
    int total = load_rooms(rooms, MAX_ROOMS), f = 0;

    for (int i = 0; i < total; i++) {
        if (strcmp(rooms[i].tarikh, t) == 0 && strcmp(rooms[i].vaziyat, "khaali") == 0)
            filt[f++] = rooms[i];
    }

    if (f == 0) printf("Otagh ba in tarikh peyda nashod.\n");
    else namayesh_otaghha(filt, f);
}
