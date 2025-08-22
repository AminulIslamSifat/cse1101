#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>



int admin_panel(){
    int choice_123;
    printf("\n1. New Card\n2. Delete Card\n3. Unlock Card\n4. History\n5. Statistics\n6. Search\n7. Exit\n    Enter your option:");
    scanf("%d", &choice_123);
    return choice_123;
}

void clear_input_buffer() {
    while (getchar() != '\n');
}


void generate_card(int amount_123, int minute_123){
    int i_123,j_123,k_123;
    srand(time(NULL));
    FILE *file_123 = fopen("cards.txt", "a+");
    if(file_123 == NULL){
        printf("Error opening the file.");
        return;
    }
    for (i_123=0; i_123<amount_123; i_123++){
        char card_123[20];
        int minutes_123[3] = {40, 60, 100};
        int price_123[3] = {50, 70, 120};
        int num_123, is_specific_123 = 0;
        for(j_123=0; j_123<20; j_123++){
            card_123[j_123] = '0' + (rand() % 10);
        }
        card_123[20] = '\0';
        for(k_123=0; k_123<3; k_123++){
            if (minutes_123[k_123] == minute_123){
                num_123 = k_123;
                is_specific_123 = 1;
            }
        }
        if (!is_specific_123){
            num_123 = rand() % 3;
        }
        fprintf(file_123, "%s %d %d\n", card_123, minutes_123[num_123], price_123[num_123]);
    }
    fclose(file_123);
}




void setup(){
    int i_123;
    char file_names_123[5][30] = {"accounts.txt", "transactions.txt", "cards.txt", "admin.txt"};

    for (i_123=0; i_123<4; i_123++){
    FILE *file_123 = fopen(file_names_123[i_123], "a+");
        if (file_123 == NULL){
            printf("Failed to create the file %s", file_names_123[i_123]);
        }else{
            fclose(file_123);
        }
    }
    FILE *file_123 = fopen("cards.txt", "r");
    if(!file_123) return;
    fseek(file_123, 0, SEEK_END);
    long size_123 = ftell(file_123);
    if (size_123 == 0){
        generate_card(1000, 0);
    }
    fclose(file_123);

    file_123 = fopen("admin.txt", "a+");
    if (file_123 == NULL){
        printf("Failed to write on admin.txt");
    }else{
        fseek(file_123, 0, SEEK_END);
        long size_123 = ftell(file_123);
        if (size_123 == 0){
            fprintf(file_123, "admin admin 0 0\n");
        }
    }
    fclose(file_123);
}



int admin_login(){
    char buffer_123[256];
    char phone_number_123[15];
    char password_123[20];

    char user_name_123[15];
    char tpassword_123[20];
    int balance_123, exist_123 = 0, is_blocked_123 = 0;

    clear_input_buffer();

    //taking user numer and their password
    printf("Enter your username or mobile number: ");
    fgets(phone_number_123, sizeof(phone_number_123), stdin);
    phone_number_123[strcspn(phone_number_123, "\n")] = '\0';
    
    //checking the credential to login or register to the account
    FILE *usr_data_file_123 = fopen("admin.txt", "r");
    if (usr_data_file_123 == NULL){
        printf("Failed to check admin data");
        return 0;
    }else{
        while(fgets(buffer_123, sizeof(buffer_123), usr_data_file_123)){

            //main logic
            if (sscanf(buffer_123, "%s %s %d %d", user_name_123, tpassword_123, &balance_123, &is_blocked_123) == 4){
                if (strcmp(phone_number_123, user_name_123) == 0){
                    exist_123 = 1;
                    printf("Enter your password: ");
                    fgets(password_123, sizeof(password_123), stdin);
                    password_123[strcspn(password_123, "\n")] = '\0';
                    if (strcmp(password_123, tpassword_123) == 0){
                        printf("Login successfull\n");
                        return 1;
                    }else{
                        printf("Wrong password. Try again later.");
                        fclose(usr_data_file_123);
                        return 0;
                    }
                }
            }
        }
    fclose(usr_data_file_123);
    }
    if (!exist_123){
        printf("No admin found with the username %s", phone_number_123);
        return 0;
    }
}




void new_card(){
    int number_123, minute_123;
    printf("How many cards and minutes: ");
    scanf("%d %d", &number_123, &minute_123);

    generate_card(number_123, minute_123);


    printf("Successfully creted %d cards for %d minute", number_123, minute_123);
}


void delete(){
    char card_123[20];
    char tcard_123[20];
    printf("Enter card number: ");
    clear_input_buffer();
    fgets(card_123, sizeof(card_123), stdin);
    card_123[strcspn(card_123, "\n")] = '\0';

    //main logic
    FILE *file_123 = fopen("cards.txt", "r");
    FILE *temp_123 = fopen("temp.txt_123", "w");
    char buffer_123[256];
    int found_123 = 0, tminute_123, tprice_123;
    while(fgets(buffer_123, sizeof(buffer_123), file_123)){
        sscanf(buffer_123, "%s %d %d", tcard_123, &tminute_123, &tprice_123);
        if (strcmp(card_123, tcard_123) == 0){
            found_123 = 1;
        }else{
            fprintf(temp_123, "%s %d %d\n", tcard_123, tminute_123, tprice_123);
        }
    }
    fclose(file_123);
    fclose(temp_123);
    if(found_123){
        remove("cards.txt");
        rename("temp.txt_123", "cards.txt");
    }else{
        remove("temp.txt_123");
        printf("Card not found.");
    }
}



void unlock(){
    char number_123[15];
    clear_input_buffer();
    printf("Enter the phone number to unblock: ");
    fgets(number_123, sizeof(number_123), stdin);
    number_123[strcspn(number_123, "\n")] = '\0';

    //main logic
    FILE *file_123 = fopen("accounts.txt", "r");
    FILE *temp_123 = fopen("temp.txt_123", "w");

    char buffer_123[256];
    int found_123 =0;
    char username_123[20];
    char password_123[20];
    int balance_123,is_blocked_123;

    while(fgets(buffer_123, sizeof(buffer_123), file_123)){
        if (sscanf(buffer_123, "%s %s %d %d", username_123, password_123, &balance_123, &is_blocked_123) == 4){
            if(strcmp(username_123, number_123) == 0){
                found_123 = 1;
                if(is_blocked_123){
                    fprintf(temp_123, "%s %s %d %d\n", username_123, password_123, balance_123, 0);
                }else{
                    fprintf(temp_123, "%s %s %d %d\n", username_123, password_123, balance_123, is_blocked_123);
                }
            }else{
                fprintf(temp_123, "%s", buffer_123);
            }
        }
    }
    if(found_123){
        printf("%s successfully unblocked.", number_123);
    }else{
        printf("No user found with the number %s", number_123);
    }
    fclose(file_123);
    fclose(temp_123);
    remove("accounts.txt");
    rename("temp.txt_123", "accounts.txt");
}


void history(){
    printf("Heres the history below: \n");
    //main logic
    printf("Card No                   Date         Time   Minute    Mobile No\n");
    FILE *history_file_123 = fopen("transactions.txt", "r");
    if (history_file_123) {
        char buffer_123[256];
        while (fgets(buffer_123, sizeof(buffer_123), history_file_123)) {
            char card_no_123[25], date_123[15], time_123[10], mobile_no_123[15];
            int minute_123;
            sscanf(buffer_123, "%s %s %s %d %s\n", card_no_123, date_123, time_123, &minute_123, mobile_no_123);
            printf("% -25s % -12s % -8s % -6d % -12s\n", card_no_123, date_123, time_123, minute_123, mobile_no_123);
        }
        fclose(history_file_123);
    }
}



void statistics(){
    int sold40_123=0, sold60_123=0, sold100_123=0;
    int rem40_123 = 0, rem60_123 = 0, rem100_123 = 0;
    char buffer_123[256];
    //main logic
    FILE *card_file_123 = fopen("cards.txt", "r");
    while(fgets(buffer_123, sizeof(buffer_123), card_file_123)){
        int minute_123;
        char card_123[20];
        sscanf(buffer_123, "%*s %d %*d", &minute_123);
        if (minute_123 == 40) rem40_123++;
        else if (minute_123 == 60) rem60_123++;
        else if (minute_123 == 100) rem100_123++;
    }
    fclose(card_file_123);

    //finding the sold data
    FILE *history_file_123 = fopen("transactions.txt", "r");
    while(fgets(buffer_123, sizeof(buffer_123), history_file_123)){
        int minute_123;
        sscanf(buffer_123, "%*s %*s %*s %d", &minute_123);
        if (minute_123 == 40) sold40_123++;
        else if (minute_123 == 60) sold60_123++;
        else if (minute_123 == 100) sold100_123++;
    }
    fclose(history_file_123);

    //printing the data
    printf("Total Card sold: 40 min: %d   60 min: %d   100 min: %d\n", sold40_123, sold60_123, sold100_123);
    printf("Total Card remains: 40 min: %d   60 min: %d   100 min: %d\n", rem40_123, rem60_123, rem100_123);
    printf("Total Amounts sold in Taka: 40 min: %d   60 min: %d   100 min: %d\n", sold40_123*50, sold60_123*70, sold100_123*120);
}




void search(){
    char number_123[15];
    char tnumber_123[15];
    clear_input_buffer();
    printf("Enter mobile number: ");
    fgets(number_123, sizeof(number_123), stdin);
    number_123[strcspn(number_123, "\n")] = '\0';
    printf("Card No                 Date         Time   Minute\n");
    //main logic
    FILE *history_file_123 = fopen("transactions.txt", "r");
    if (history_file_123) {
        char buffer_123[256];
        while (fgets(buffer_123, sizeof(buffer_123), history_file_123)) {
            char card_no_123[25], date_123[15], time_123[10];
            int minute_123;
            sscanf(buffer_123, "%s %s %s %d %s\n", card_no_123, date_123, time_123, &minute_123, tnumber_123);
            if (strcmp(tnumber_123, number_123) == 0) {
                printf("% -25s % -12s % -8s %d\n", card_no_123, date_123, time_123, minute_123);
            }
        }
        fclose(history_file_123);
    }
}


void user_panel(){
    char card_123[25];
    char tcard_123[25];
    int choice_123, minute_123, card_found_123 = 0, err_123 = 0, account_found_123 = 0;
    char buffer_123[256];
    char user_name_123[20];
    int balance_123, tminute_123, price_123;
    char mobile_number_123[20];
    char password_123[20];
    int is_blocked_123 = 0;

    clear_input_buffer();

    printf("Enter your mobile number: ");
    fgets(mobile_number_123, sizeof(mobile_number_123), stdin);
    mobile_number_123[strcspn(mobile_number_123, "\n")] = '\0';

    //checking if the user account exist or not
    FILE *account_file_123 = fopen("accounts.txt", "r");
    if (account_file_123) {
        char buffer_123_inner[256];
        char tpassword_123[20];

        while (fgets(buffer_123_inner, sizeof(buffer_123_inner), account_file_123)) {
            sscanf(buffer_123_inner, "%s %s %d %d", user_name_123, tpassword_123, &balance_123, &is_blocked_123);
            if (strcmp(mobile_number_123, user_name_123) == 0) {
                account_found_123 = 1;
                printf("Enter your password: ");
                fgets(password_123, sizeof(password_123), stdin);
                password_123[strcspn(password_123, "\n")] = '\0';
                if (strcmp(password_123, tpassword_123) == 0) {
                    printf("Login successful!\n");
                } else {
                    printf("Incorrect password. Please try again.\n");
                    return;
                }
                break;
            }
        }
        fclose(account_file_123);

        if (!account_found_123) {
            printf("Account not found. New account will be created\n");
            printf("Set your password: ");
            fgets(password_123, sizeof(password_123), stdin);
            password_123[strcspn(password_123, "\n")] = '\0';

            // Create a new account
            FILE *account_file_123_a_123 = fopen("accounts.txt", "a");
            if (account_file_123_a_123) {
                fprintf(account_file_123_a_123, "%s %s %d %d\n", mobile_number_123, password_123, 0, 0);
                fclose(account_file_123_a_123);
                printf("Account created successfully!\n");
            } else {
                printf("Error creating account.\n");
            }
        }
    }

    while(1){
        FILE *account_file_123_loop = fopen("accounts.txt", "r");
        FILE *card_file_123_loop = fopen("cards.txt", "r");

        printf("\n\nWelcome to the user_panel\n   1. Account\n   2. Recharge\n   3. Buy card\n   4. Exit\n       Enter your choice: ");
        scanf("%d", &choice_123);
        if (choice_123 == 1){
            while (fgets(buffer_123, sizeof(buffer_123), account_file_123_loop)){
                sscanf(buffer_123, "%s %*s %d", user_name_123, &balance_123);
                if (strcmp(mobile_number_123, user_name_123) == 0){
                    printf("Welcome %s in your account.\n   Your account balance is %d\n", user_name_123, balance_123);
                }
            }
            fclose(account_file_123_loop);
            fclose(card_file_123_loop);
        }else if(choice_123 == 2){
            if(is_blocked_123){
                printf("Your account is blocked. Please contact the admin to unblock your account.\n");
                fclose(account_file_123_loop);
                fclose(card_file_123_loop);
                return;
            }
            printf("Enter the card number: ");
            clear_input_buffer();
            fgets(card_123, sizeof(card_123), stdin);
            card_123[strcspn(card_123,"\n")] = '\0';
            rewind(card_file_123_loop);
            while(fgets(buffer_123, sizeof(buffer_123), card_file_123_loop)){
                sscanf(buffer_123, "%s %d %*d", tcard_123, &minute_123);
                if (strcmp(tcard_123, card_123) == 0){
                    //deleting the card from the card file
                    FILE *card_temp_123 = fopen("card_temp_123.txt", "w");
                    if(!card_temp_123) printf("Error updating the card details");
                    else{
                        rewind(card_file_123_loop);
                        while(fgets(buffer_123, sizeof(buffer_123), card_file_123_loop)){
                            sscanf(buffer_123, "%s %d %d", tcard_123, &tminute_123, &price_123);
                            if (strcmp(tcard_123, card_123) == 0){
                                // Card found, do not write it to the temp file
                            }else{
                                fprintf(card_temp_123, "%s %d %d\n", tcard_123, tminute_123, price_123);
                            }
                        }
                        fclose(card_temp_123);
                        fclose(card_file_123_loop);
                        card_file_123_loop = NULL;
                        rename("card_temp_123.txt", "cards.txt");
                    }

                    FILE *temp_123 = fopen("temp_123.txt", "w");
                    if(!temp_123) printf("Error updating the account details");
                    else{
                        rewind(account_file_123_loop);
                        while(fgets(buffer_123, sizeof(buffer_123), account_file_123_loop)){
                            sscanf(buffer_123, "%s %*s %d", user_name_123, &balance_123);
                            if (strcmp(user_name_123, mobile_number_123) == 0){
                                printf("Card found, your balance is %d and you are recharged with %d minutes.\n", balance_123, minute_123);
                                fprintf(temp_123, "%s %s %d %d\n", user_name_123, password_123, balance_123 + minute_123, 0);
                            }else{
                                fprintf(temp_123, "%s %s %d %d\n", user_name_123, password_123, balance_123, 0);
                            }
                        }
                    }
                    fclose(temp_123);
                    fclose(account_file_123_loop);
                    account_file_123_loop = NULL;
                    remove("accounts.txt");
                    rename("temp_123.txt", "accounts.txt");
                    card_found_123 = 1;

                    //saving the transaction history with card_number date time minute mobile_number
                    char time_buffer_123_123[100];
                    time_t t_123_123 = time(NULL);
                    struct tm *now_123_123 = localtime(&t_123_123);
                    strftime(time_buffer_123_123, sizeof(time_buffer_123_123), "%d/%m/%Y %H:%M", now_123_123);
                    FILE *history_file_123 = fopen("transactions.txt", "a");
                    if (history_file_123) {
                        fprintf(history_file_123, "%s %s %d %s\n", tcard_123, time_buffer_123_123, minute_123, mobile_number_123);
                        fclose(history_file_123);
                    }
                    break; // Card found, break out of the loop
                }
            }
            if (!card_found_123){
                err_123 ++;
                if(err_123 == 3){
                    printf("You have entered wrong card 3 times. Your account is blocked. Please contact the admin to unblock your account.\n");
                    //block the user account
                    FILE *temp_123 = fopen("temp_123.txt", "w");
                    if(!temp_123) printf("Error updating the account details");
                    else{
                        rewind(account_file_123_loop);
                        while(fgets(buffer_123, sizeof(buffer_123), account_file_123_loop)){
                            sscanf(buffer_123, "%s %*s %d %d", user_name_123, &balance_123, &is_blocked_123);
                            if (strcmp(user_name_123, mobile_number_123) == 0){
                                fprintf(temp_123, "%s %s %d %d\n", user_name_123, password_123, balance_123, 1);
                            }else{
                                fprintf(temp_123, "%s %s %d %d\n", user_name_123, password_123, balance_123, is_blocked_123);
                            }
                        }
                    }
                    fclose(temp_123);
                    fclose(account_file_123_loop);
                    account_file_123_loop = NULL;
                    remove("accounts.txt");
                    rename("temp_123.txt", "accounts.txt");
                    fclose(card_file_123_loop);
                    card_file_123_loop = NULL;
                    return;
                }
                printf("Wrong input for the %d times. You will be blocked after 3 wrong input.", err_123);
            }
            if (account_file_123_loop) fclose(account_file_123_loop);
            if (card_file_123_loop) fclose(card_file_123_loop);
        }else if(choice_123 == 3){
            rewind(card_file_123_loop);
            printf("1. 40 minutes card\n2. 60 minutes card\n3. 100 minutes card\n   Enter your choices: ");
            scanf("%d", &choice_123);
            if (choice_123 == 1){
                minute_123 = 40;
            }else if (choice_123 == 2){
                minute_123 = 60;
            }else if(choice_123 == 3){
                minute_123 = 100;
            }else{
                minute_123 = 0;
                printf("Wrong input, please try again.");
            }
            if (minute_123){
                card_found_123 = 0;
                //read the card file and check for the right minute card and give the first occurance
                rewind(card_file_123_loop);
                while(fgets(buffer_123, sizeof(buffer_123), card_file_123_loop)){
                    sscanf(buffer_123, "%s %d %*d", tcard_123, &tminute_123);
                    if (tminute_123 == minute_123){
                        printf("Your requested card: %s\n", tcard_123);
                        card_found_123 = 1;
                        break;
                    }
                }
                if (!card_found_123){
                    printf("Sorry no card available");
                }
            }else{
                printf("Invalid details.");
            }
            fclose(account_file_123_loop);
            fclose(card_file_123_loop);
        }else if(choice_123 == 4){
            fclose(account_file_123_loop);
            fclose(card_file_123_loop);
            return;
        }else{
            printf("Wrong input. Try again\n");
            fclose(account_file_123_loop);
            fclose(card_file_123_loop);
        }
    }
    fgets(card_123, sizeof(card_123), stdin);
    card_123[strcspn(card_123, "\n")] = '\0';
}

int main(){
    int panel_123, success_123 = 0;
    setup();                                //creating necessary file

    while (1){
        int choice_123;
        printf("Login panel\n   1. Admin\n   2. User\n   3. Exit\n      Enter your choice: ");
        scanf("%d", &panel_123);
        if(panel_123 == 1){
            success_123 = admin_login();
        }
        if (success_123 == 1){
            while(success_123){
                choice_123 = admin_panel();
                switch (choice_123){
                    case 1:
                        new_card();
                        break;
                    case 2:
                        delete();
                        break;
                    case 3:
                        unlock();
                        break;
                    case 4:
                        history();
                        break;
                    case 5:
                        statistics();
                        break;
                    case 6:
                        search();
                        break;
                    case 7:
                        success_123 = 0;
                        break;
                }
            }
        }else if(panel_123 == 2){
            user_panel();
        }else if(panel_123 == 3){
            return 0;
        }else{
            printf("Failed to login");
        }
    }
    return 0;
}
