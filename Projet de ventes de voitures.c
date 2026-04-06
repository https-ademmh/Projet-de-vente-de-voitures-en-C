#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char brand[30];
    char model[30];
    int year;
    float price;
    int available;
} Car;

typedef struct {
    int id;
    int car_id;
    char buyer[30];
    float price;
} Sale;

Car cars[MAX];
Sale sales[MAX];
int car_count = 0, sale_count = 0;

void add_car() {
    Car c;
    c.id = car_count + 1;
    printf("Marque: "); scanf("%s", c.brand);
    printf("Modele: "); scanf("%s", c.model);
    printf("Annee: ");  scanf("%d", &c.year);
    printf("Prix: "); scanf("%f", &c.price);
    c.available = 1;
    cars[car_count++] = c;
    printf("Voiture ajoutee.\n");
}

void delete_car() {
    int id;
    printf("ID de la voiture a supprimer: "); scanf("%d", &id);
    for (int i = 0; i < car_count; i++) {
        if (cars[i].id == id) {
            cars[i] = cars[--car_count];
            printf("Supprimee.\n"); return;
        }
    }
    printf("Non trouvee.\n");
}

void list_cars() {
    if (car_count == 0) { printf("Aucune voiture.\n"); return; }
    printf("\n%-5s %-15s %-15s %-6s %-10s\n", "ID", "Marque", "Modele", "Annee", "Prix");
    for (int i = 0; i < car_count; i++)
        if (cars[i].available)
            printf("%-5d %-15s %-15s %-6d %.2f\n", cars[i].id, cars[i].brand, cars[i].model, cars[i].year, cars[i].price);
}

void view_sales() {
    if (sale_count == 0) { printf("Aucune vente.\n"); return; }
    printf("\n%-5s %-10s %-15s %-10s\n", "ID", "ID Voiture", "Acheteur", "Prix");
    for (int i = 0; i < sale_count; i++)
        printf("%-5d %-10d %-15s %.2f\n", sales[i].id, sales[i].car_id, sales[i].buyer, sales[i].price);
}

void admin_menu() {
    int choice;
    do {
        printf("\n--- ADMIN ---\n1. Voir les voitures\n2. Ajouter une voiture\n3. Supprimer une voiture\n4. Voir les ventes\n0. Retour\nChoix: ");
        scanf("%d", &choice);
        if (choice == 1) list_cars();
        else if (choice == 2) add_car();
        else if (choice == 3) delete_car();
        else if (choice == 4) view_sales();
    } while (choice != 0);
}

void buy_car() {
    int id; char buyer[30];
    list_cars();
    printf("ID de la voiture a acheter: "); scanf("%d", &id);
    for (int i = 0; i < car_count; i++) {
        if (cars[i].id == id && cars[i].available) {
            printf("Votre nom: "); scanf("%s", buyer);
            cars[i].available = 0;
            Sale s = { sale_count + 1, id, "", cars[i].price };
            strcpy(s.buyer, buyer);
            sales[sale_count++] = s;
            printf("Achat reussi! Total: %.2f\n", cars[i].price);
            return;
        }
    }
    printf("Voiture non disponible.\n");
}

void client_menu() {
    int choice;
    do {
        printf("\n--- CLIENT ---\n1. Voir les voitures\n2. Acheter une voiture\n0. Retour\nChoix: ");
        scanf("%d", &choice);
        if (choice == 1) list_cars();
        else if (choice == 2) buy_car();
    } while (choice != 0);
}

int main() {
    cars[0] = (Car){1, "Toyota", "Corolla", 2023, 20000, 1};
    cars[1] = (Car){2, "Honda", "Civic", 2022, 22000, 1};
    cars[2] = (Car){3, "Ford", "Mustang", 2024, 35000, 1};
    cars[3] = (Car){4, "Tesla", "Model 3", 2023, 45000, 1};
    car_count = 4;

    int choice;
    do {
        printf("\n=== VENTE DE VOITURES ===\n1. Client\n2. Admin\n0. Quitter\nChoix: ");
        scanf("%d", &choice);
        if (choice == 1) client_menu();
        else if (choice == 2) admin_menu();
    } while (choice != 0);
    return 0;
}
