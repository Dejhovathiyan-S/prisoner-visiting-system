#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

typedef struct {
    char person_in_jail_unique_id[50];
    char visitor_name[50];
    char visitor_native[50];
    char visitor_password[50];
    int visitor_id;
    int request_id;
    char request_status[50];
} Visitor;

typedef struct {
    char admin_id[6];
    char admin_password[50];
} Admin;

Visitor visitors[100];
Admin admins[100];
int visitor_count = 0;
int admin_count = 0;

int is_alpha(char *str) {
    for(int i = 0; str[i]; i++) {
        if(!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}

int is_alnum(char *str) {
    for(int i = 0; str[i]; i++) {
        if(!isalnum(str[i])) {
            return 0;
        }
    }
    return 1;
}

void signup_visitor() {
    printf("Enter Person in Jail Unique ID: ");
    scanf("%s", visitors[visitor_count].person_in_jail_unique_id);
    do {
        printf("Enter Visitor Name (alphabets only): ");
        scanf("%s", visitors[visitor_count].visitor_name);
    } while (!is_alpha(visitors[visitor_count].visitor_name));
    printf("Enter Visitor Native: ");
    scanf("%s", visitors[visitor_count].visitor_native);
    do {
        printf("Enter Visitor Password (minimum 6 characters, at least one alphabet and one number): ");
        scanf("%s", visitors[visitor_count].visitor_password);
    } while (strlen(visitors[visitor_count].visitor_password) < 6 || !is_alnum(visitors[visitor_count].visitor_password));
    srand(time(0));
    visitors[visitor_count].visitor_id = rand() % 900000 + 100000;
    printf("Signup successful. Your visitor ID is %d\n", visitors[visitor_count].visitor_id);
    visitor_count++;
}

void signup_admin() {
    printf("Enter Admin ID: ");
    scanf("%s", admins[admin_count].admin_id);
    printf("Enter Admin Password: ");
    scanf("%s", admins[admin_count].admin_password);
    printf("Signup successful.\n");
    admin_count++;
}

int login_visitor() {
    int visitor_id;
    char visitor_password[50];
    printf("Enter Visitor ID: ");
    scanf("%d", &visitor_id);
    printf("Enter Visitor Password: ");
    scanf("%s", visitor_password);
    for (int i = 0; i < visitor_count; i++) {
        if (visitors[i].visitor_id == visitor_id) {
            if (strcmp(visitors[i].visitor_password, visitor_password) == 0) {
                printf("Login successful.\n");
                return i;
            } else {
                printf("Login failed due to incorrect details. Try again.\n");
                return -1;
            }
        }
    }
    printf("Visitor ID not found. Try again.\n");
    return -1;
}

void login_admin() {
    char admin_id[6];
    char admin_password[50];
    printf("Enter Admin ID: ");
    scanf("%s", admin_id);
    printf("Enter Admin Password: ");
    scanf("%s", admin_password);
    for (int i = 0; i < admin_count; i++) {
        if (strcmp(admins[i].admin_id, admin_id) == 0) {
            if (strcmp(admins[i].admin_password, admin_password) == 0) {
                printf("Login successful.\n");
                return;
            } else {
                printf("Login failed due to incorrect details. Try again.\n");
                return;
            }
        }
    }
    printf("Admin ID not found. Please sign up first.\n");
}

void in_jail_request(int visitor_index) {
    char visit_reason[100];
    int num_visitors;
    printf("Enter Visit Reason: ");
    scanf("%s", visit_reason);
    printf("Enter Number of Persons Accommodating Visitor (maximum 3): ");
    scanf("%d", &num_visitors);
    if (num_visitors > 3) {
        printf("3 is the maximum number of members allowed.\n");
        return;
    }
    printf("Slot Timings:\n1. 7 AM to 8 AM\n2. 8 AM to 9 AM\n3. 5 PM to 6 PM\n");
    printf("Your request is successfully saved and held for verifications.\n");
    visitors[visitor_index].request_id = rand() % 9000 + 1000;
    strcpy(visitors[visitor_index].request_status, "Pending");
    printf("Your request ID is %d\n", visitors[visitor_index].request_id);
}

void off_jail_request(int visitor_index)  {
    char reason[100];
    int num_days;
    char court_order;
    printf("Enter Reason: ");
    scanf("%s", reason);
    printf("Enter Number of Days Applying for Allowing from Jail: ");
    scanf("%d", &num_days);
    printf("Court Order There (Y/N): ");
    scanf(" %c", &court_order);
    printf("Your request is successfully saved and held for verifications.\n");
    visitors[visitor_index].request_id = rand() % 9000 + 1000;
    strcpy(visitors[visitor_index].request_status, "Pending");
    printf("Your request ID is %d\n", visitors[visitor_index].request_id);
}

void verify_request() {
    int pending_count = 0;
    for (int i = 0; i < visitor_count; i++) {
        if (strcmp(visitors[i].request_status, "Pending") == 0) {
            pending_count++;
        }
    }
    if (pending_count == 0) {
        printf("No pending requests.\n");
        return;
    }
    printf("There are %d pending requests.\n", pending_count);
    printf("Type 'view' to view the requests: ");
    char command[5];
    scanf("%s", command);
    if (strcmp(command, "view") == 0) {
        for (int i = 0; i < visitor_count; i++) {
            if (strcmp(visitors[i].request_status, "Pending") == 0) {
                printf("Visitor ID: %d\n", visitors[i].visitor_id);
                printf("Request ID: %d\n", visitors[i].request_id);
                printf("1. Approve\n2. Deny\nChoose an option: ");
                int verify_option;
                scanf("%d", &verify_option);
                if (verify_option == 1) {
                    strcpy(visitors[i].request_status, "Approved");
                    printf("Request ID %d approved successfully.\n", visitors[i].request_id);
                } else if (verify_option == 2) {
                    strcpy(visitors[i].request_status, "Denied");
                    printf("Request ID %d denied successfully.\n", visitors[i].request_id);
                } else {
                    printf("Invalid option. Try again.\n");
                }
            }
        }
    }
}

void check_request_status(int visitor_index) {
    printf("Enter Request ID: ");
    int request_id;
    scanf("%d", &request_id);
    for (int i = 0; i < visitor_count; i++) {
        if (visitors[i].request_id == request_id) {
            printf("Request ID: %d\n", visitors[i].request_id);
            printf("Status: %s\n", visitors[i].request_status);
            return;
        }
    }
    printf("Request ID not found. Try again.\n");
}

int main() {
    while (1) {
        printf("1. Signup\n2. Login\n3. Exit\nChoose an option: ");
        int action;
        scanf("%d", &action);
        if (action == 1) {
            printf("1. Visitor\n2. Admin\nChoose an option: ");
            int signup_option;
            scanf("%d", &signup_option);
            if (signup_option == 1) {
                signup_visitor();
            } else if (signup_option == 2) {
                signup_admin();
            } else {
                printf("Invalid option. Choose correctly.\n");
            }
        } else if (action == 2) {
            printf("1. Visitor\n2. Admin\nChoose an option: ");
            int login_option;
            scanf("%d", &login_option);
            if (login_option == 1) {
                int visitor_index = login_visitor();
                if (visitor_index != -1) {
                    printf("1. In Jail Request\n2. Off Jail Request\n3. Check Request Status\nChoose an option: ");
                    int request_option;
                    scanf("%d", &request_option);
                    if (request_option == 1) {
                        in_jail_request(visitor_index);
                    } else if (request_option == 2) {
                        off_jail_request(visitor_index);
                    } else if (request_option == 3) {
                        check_request_status(visitor_index);
                    } else {
                        printf("Invalid option. Choose correctly.\n");
                    }
                }
            } else if (login_option == 2) {
                if (admin_count == 0) {
                    printf("No admin has signed up yet. Please sign up first.\n");
                } else {
                    login_admin();
                    printf("1. Verify Request\nChoose an option: ");
                    int admin_option;
                    scanf("%d", &admin_option);
                    if (admin_option == 1) {
                        verify_request();
                    } else {
                        printf("Invalid option. Choose correctly.\n");
                    }
                }
            } else {
                printf("Invalid option. Choose correctly.\n");
            }
        } else if (action == 3) {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Invalid option. Choose correctly.\n");
        }
    }
    return 0;
}
