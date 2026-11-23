#include <stdio.h>
#include <string.h>
#include <time.h>

#define NOM_RESTO "Pizza Pour Tous"
#define TEL_RESTO "+237 620 239 480"
#define ADR_RESTO "Keyce Titi garage"

int main() {
    int choix;
	  int numero_plat;
	   int quantite; 
	   int numero_facture = 0;
	   int total_repas_vendu = 0;
	   float nb_repas;
    char type_pizza;
	 char mode_payment;
	 char  encore; 
	 int  numero_telephone; 
	 char address;
	 char date_heure;
    double prix_repas; 
	 float sous_total; 
	 float tps; 
	 float tvq;
	 float total_facture;
	  float total_ventes = 0.0;
     const time_t maintenant = time(NULL);

    printf("=======================================================\n");
    printf("BIENVENUE DANS NOTRE RESTAURANT %s\n", NOM_RESTO);
    printf("Tel : %s | Adresse : %s\n", TEL_RESTO, ADR_RESTO);
    printf("=======================================================\n\n");

    do {
        printf("--- MENU PRINCIPAL ---\n");
        printf("1. Facturer une commande\n");
        printf("2. Afficher le nombre total de repas vendus et le montant total des ventes\n");
        printf("3. Quitter le programme\n");
        printf("Votre choix (1, 2 ou 3) : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                sous_total = 0.0;
                nb_repas = 0;

                printf("\n--- NOUVELLE COMMANDE ---\n");
                printf("Entrer le numero de telephone : ");
                scanf(" %s", numero_telephone);

                printf("Entrer l'adresse : ");
                scanf(" %s", address);

                do {
                    printf("\n3. 1 Medium 12 Pizza + 1 Small shawama + 1 Pepsi (355 ml) : $20.49\n");
                    printf("4. 1 Medium 12 Pizza + 10 Chicken Wings + Fries + 1 Pepsi (355 ml) : $21.99\n");
                    printf("8. 1 Large 14 Pizza + 1 Medium Shawama + 1 Pepsi (355 ml) : $24.49\n");
                    printf("9. 1 Large 14 Pizza + 12 Chicken Wings + Fries + 1 Pepsi (355 ml) : $25.99\n");
                    printf("13. 1 X-Large 16 Pizza + 1 Large Shawama + 1 Pepsi (355 ml) : $28.49\n");
                    printf("14. 1 X-Large 16 Pizza + 15 Chicken Wings + 1 Pepsi (355 ml) : $29.99\n");
                    printf("Entrer le numero du repas (3, 4, 8, 9, 13 ou 14) : ");
                    scanf("%d", &numero_plat);

                    switch (numero_plat) {
                        case 3:  prix_repas = 20.49; break;
                        case 4:  prix_repas = 21.99; break;
                        case 8:  prix_repas = 24.49; break;
                        case 9:  prix_repas = 25.99; break;
                        case 13: prix_repas = 28.49; break;
                        case 14: prix_repas = 29.99; break;
                        default: prix_repas = 20.49; break;
                    }

                    printf("Type de plat (v/V, f/F, t/T, e/E, m/M) : ");
                    scanf(" %c", &type_pizza);

                    switch (type_pizza) {
                        case 'v': case 'V': case 'f': case 'F':
                        case 't': case 'T': case 'e': case 'E':
                        case 'm': case 'M':
                            break;
                        default:
                            type_pizza = 'V';
                            break;
                    }

                    printf("Nombre de repas : ");
                    scanf("%d", &quantite);

                    sous_total += prix_repas * quantite;
                    nb_repas += quantite;
                    total_repas_vendu += quantite;

                    printf("Voulez-vous ajouter un autre repas ? (o/O = Oui, n/N = Non) : ");
                    scanf(" %c", &encore);
                } while (encore == 'o' || encore == 'O');

                /* Execute directement apres la boucle des repas */
                printf("Entrer le mode de paiement (C=Cash, D=Debit, R=Credit) : ");
                scanf(" %c", &mode_payment);

                tps = sous_total * 0.05;
                tvq = sous_total * 0.09975;
                total_facture = sous_total + tps + tvq;
                total_ventes += total_facture;
                numero_facture++;
                
                
                 time_t maintenant;
                maintenant = time(NULL);
                strftime(date_heure, sizeof(date_heure), "%d/%m/%Y %H:%M:%S", localtime(&maintenant));

                printf("\n================================================\n");
                printf("                     FACTURE\n");
                printf("================================================\n");
                printf("Facture N°        : %d\n", numero_facture);
                printf("Date et heure     : %s\n", date_heure);
                printf("Telephone         : %s\n", numero_telephone);
                printf("Adresse           : %s\n", address);
                printf("Quantite totale   : %d\n", nb_repas);
                printf("Type de pizza     : %c\n", type_pizza);

                switch (mode_payment) {
                    case 'C': case 'c':
                        printf("Mode de paiement  : Cash\n");
                        break;
                    case 'D': case 'd':
                        printf("Mode de paiement  : Debit\n");
                        break;
                    case 'R': case 'r':
                        printf("Mode de paiement  : Credit\n");
                        break;
                    default:
                        printf("Mode de paiement  : Cash\n");
                        break;
                }

                printf("------------------------------------------------\n");
                printf("Sous-total        : $%.2f\n", sous_total);
                printf("TPS (5%%)          : $%.2f\n", tps);
                printf("TVQ (9.975%%)      : $%.2f\n", tvq);
                printf("TOTAL A PAYER     : $%.2f\n", total_facture);
                printf("================================================\n\n");
                break;

            case 2:
                maintenant = time(NULL);
                strftime(date_heure, sizeof(date_heure), "%d/%m/%Y %H:%M:%S", localtime(&maintenant));
                printf("\n================== RAPPORT DES VENTES ================\n");
                printf("Date et heure actuelles  : %s\n", date_heure);
                printf("Total des repas vendus   : %d\n", total_repas_vendu);
                printf("Total des ventes         : $%.2f\n", total_ventes);
                printf("======================================================\n\n");
                break;

            case 3:
                printf("\nMerci et a la prochaine !\n");
                break;

            default:
                printf("\nOption invalide.\n\n");
                break;
        }
    } while (choix != 3);

    return 0;
}
