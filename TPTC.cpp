/*
 * ============================================================================
 * Section 1 — File Header Comment
 * ============================================================================
 * File Name   : FacturationTPT.c
 * Student Name: KALDJOB GRACE PASCALE PRISCILLE
 * Course      :C PROGRAMMING LANGUAGE
 * Date        : 03-12-2026
 * Description : Invoice Management System for Toiture-Pour-Tous Cameroon
 *               (TPT-CM). Handles customer and roofing input validation,
 *               invoice calculation in FCFA (including 19.25% VAT), formatted
 *               invoice display, and session summary tracking.
 * ============================================================================
 */





#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define COMPANY_NAME "Toiture-Pour-Tous Cameroon (TPT-CM)"
#define COMPANY_ADDRESS " Rue des Manguiers, Bonamoussadi, Douala, Cameroon"
#define COMPANY_TELEPHONE "+237 6XX XXX XXX"
#define WelcomeMessage 

#define VAT_RATE = 0.1925(19.25%)

#define PRICE_MAT_1 = 18,000
 #define PRICE_MAT_2 = 22,500
 #define PRICE_MAT_3 = 15,000
 #define PRICE_MAT_4 = 12,500
 #define PRICE_MAT_5 = 9,500
 #define PRICE_MAT_6 = 15,500
 #define PRICE_MAT_7 = 20,000
 
 void displayWelcomeMessage(void);
int inputMenuChoice(void);
void inputCustomerSurname(char surname[]);
void inputCustomerFirstName(char firstName[]);
void inputTelephoneNumber(char phone[]);
void inputCustomerAddress(char address[]);
int inputRoofTypeID(void);
int inputFlatRoofMaterialID(void);
int inputPitchedRoofMaterialID(void);
double inputRoofArea(void);
char inputPaymentMethod(void);

double determineMaterialPrice(int materialID);
double calculateSubtotal(double area, double pricePerM2);
double calculateVAT(double subtotal);
double calculateInvoiceTotal(double subtotal, double vat);
int incrementInvoiceNumber(int currentNumber);
double calculateTotalInvoicesValue(double currentTotal, double accumulatedTotal);
int incrementNumberOfInvoices(int currentCount);


void getMaterialName(int materialID, char materialName[]);
void getMaterialLifespan(int materialID, char lifespan[]);
void getPaymentMethodName(char paymentMethod, char paymentName[]);
void getRoofTypeName(int roofTypeID, char roofTypeName[]);
void displayInvoice(int invoiceNumber, const char surname[], const char firstName[], const char phone[], const char address[], const char roofType[], const char materialName[], const char lifespan[], double area,const char paymentMethod[], double pricePerM2, double subtotal,double vat, double total);
void displaySessionSummary(int invoiceCount, double totalValue);

 
 int main(void){
 	int menuChoice;
    int invoiceNumber = 0;
    int invoiceCount = 0;
    double totalSessionValue = 0.0;
    
  
    char surname[30];
    char firstName[30];
    char phone[15];
    char address[85];
    int roofTypeID;
    int materialID;
    char paymentChar;
    int flatRoofMaterialID;
    int  pitchedRoofMaterialID;
    int  roofArea;

    double pricePerM2;
    double subtotal;
    double vatAmount;
    double invoiceTotal;

    char roofTypeName[20];
    char materialName[40];
    char materialLifespan[30];
    char paymentMethodName[20];
    
    displayWelcomeMessage();
    
    do{
    	 printf("\n==================== MAIN MENU ====================\n");
        printf("1. Create and display a new roofing invoice\n");
        printf("2. Display number of invoices and total value\n");
        printf("3. Exit the program\n");
        printf("===================================================\n");

        menuChoice = inputMenuChoice();

        if (menuChoice == 1) {
            printf("\n--- New Roofing Invoice ---\n");

            inputCustomerSurname(surname);
            inputCustomerFirstName(firstName);
            inputTelephoneNumber(phone);
            inputCustomerAddress(address);

            roofTypeID = inputRoofTypeID();
            if (roofTypeID == 1) {
                materialID = inputFlatRoofMaterialID();
            } else {
                materialID = inputPitchedRoofMaterialID();
            }

            roofArea = inputRoofArea();
            paymentChar = inputPaymentMethod();

            pricePerM2 = determineMaterialPrice(materialID);
            subtotal = calculateSubtotal(roofArea, pricePerM2);
            vatAmount = calculateVAT(subtotal);
            invoiceTotal = calculateInvoiceTotal(subtotal, vatAmount);

            invoiceNumber = incrementInvoiceNumber(invoiceNumber);
            totalSessionValue = calculateTotalInvoicesValue(invoiceTotal, totalSessionValue);
            invoiceCount = incrementNumberOfInvoices(invoiceCount);

            getRoofTypeName(roofTypeID, roofTypeName);
            getMaterialName(materialID, materialName);
            getMaterialLifespan(materialID, materialLifespan);
            getPaymentMethodName(paymentChar, paymentMethodName);

            displayInvoice(invoiceNumber, surname, firstName, phone, address,
                           roofTypeName, materialName, materialLifespan, roofArea,
                           paymentMethodName, pricePerM2, subtotal, vatAmount, invoiceTotal);

        } else if (menuChoice == 2) {
            displaySessionSummary(invoiceCount, totalSessionValue);

        } else if (menuChoice == 3) {
            printf("\nThank you for using the %s invoicing system. Goodbye!\n", COMPANY_NAME);
        }

    } while (menuChoice != 3);

    return 0;
}

	
 
