#ifndef SYSTEM_TYPES_H
#define SYSTEM_TYPES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Date representation */
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
} Date;

/* Donor representation */
typedef struct {
    char id[15];
    char name[100];
    char contact[20];
    char address[200];
    char username[50];
    char password[50];
} Donor;

/* NGO / Recipient representation */
typedef struct {
    char id[15];
    char name[100];
    char contact[20];
    char address[200];
    char username[50];
    char password[50];
} NGO;

/* Food Item representation */
typedef struct {
    char id[15];
    char donor_id[15];
    char name[100];
    char type[50]; /* e.g., Cooked, Perishable, Dry Goods */
    double quantity; /* in kilograms or portions */
    Date expiry;
    char status[20]; /* "AVAILABLE", "ALLOCATED", "EXPIRED" */
} FoodItem;

/* Request representation */
typedef struct {
    char request_id[15];
    char ngo_id[15];
    char preferred_type[50];
    double quantity_needed;
    Date request_date;
} DonationRequest;

/* Transaction representation */
typedef struct {
    char transaction_id[15];
    char food_id[15];
    char donor_id[15];
    char ngo_id[15];
    double quantity_allocated;
    Date allocation_date;
} Transaction;

#endif /* SYSTEM_TYPES_H */
