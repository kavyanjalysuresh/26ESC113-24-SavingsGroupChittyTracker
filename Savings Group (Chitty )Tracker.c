#include <stdio.h>

#define MAX_MEMBERS 50

int main() {
    char names[MAX_MEMBERS][50];
    float monthlyAmount[MAX_MEMBERS];
    int paidStatus[MAX_MEMBERS];

    int count = 0;
    int choice = 0;

    while (choice != 4) {
        printf("\n==========================================\n");
        printf(" SAVINGS GROUP (CHITTY) TRACKER MENU\n");
        printf("==========================================\n");
        printf("1. Add Member\n");
        printf("2. Mark This Month's Payment\n");
        printf("3. View Members & Collection Summary\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {

            // F1: Add Member
            case 1: {
                if (count >= MAX_MEMBERS) {
                    printf("Error: Member list is full.\n");
                } else {
                    printf("Enter member name: ");
                    scanf(" %49[^\n]", names[count]);

                    printf("Enter monthly contribution amount: ");
                    scanf("%f", &monthlyAmount[count]);

                    paidStatus[count] = 0;
                    count++;

                    printf("Member added! Auto-assigned S.No.: %d\n",
                           count);
                }
                break;
            }

            // F2: Mark Payment
            case 2: {
                if (count == 0) {
                    printf("No members registered yet.\n");
                } else {
                    int sno;

                    printf("Enter member S.No. (1 to %d): ", count);
                    scanf("%d", &sno);

                    if (sno < 1 || sno > count) {
                        printf("Error: Invalid S.No.\n");
                    }
                    else if (paidStatus[sno - 1] == 1) {
                        printf("Error: %s has already paid this month!\n",
                               names[sno - 1]);
                    }
                    else {
                        paidStatus[sno - 1] = 1;

                        printf("Payment successfully marked as Paid for %s.\n",
                               names[sno - 1]);
                    }
                }
                break;
            }

            // F3: View Members and Collection Summary
            case 3: {
                if (count == 0) {
                    printf("No members to display.\n");
                } else {
                    int i, viewChoice;
                    int paidCount = 0;
                    int unpaidCount = 0;

                    float totalExpected = 0.0f;
                    float totalCollected = 0.0f;

                    printf("\n1. View All Members\n");
                    printf("2. View Unpaid Members Only\n");
                    printf("Enter your choice: ");
                    scanf("%d", &viewChoice);

                    if (viewChoice != 1 && viewChoice != 2) {
                        printf("Invalid choice!\n");
                        break;
                    }

                    printf("\n%-6s %-24s %-15s %-12s\n",
                           "S.No.", "Member Name",
                           "Monthly Amt", "Status");

                    printf("-----------------------------------------------------------\n");

                    for (i = 0; i < count; i++) {

                        totalExpected += monthlyAmount[i];

                        if (paidStatus[i] == 1) {
                            totalCollected += monthlyAmount[i];
                            paidCount++;
                        } else {
                            unpaidCount++;
                        }

                        if (viewChoice == 1 || paidStatus[i] == 0) {
                            printf("%-6d %-24s %-15.2f %-12s\n",
                                   i + 1,
                                   names[i],
                                   monthlyAmount[i],
                                   paidStatus[i] == 1 ? "Paid" : "Not Paid");
                        }
                    }

                    printf("-----------------------------------------------------------\n");

                    if (viewChoice == 2) {
                        printf("Total Unpaid Members: %d\n", unpaidCount);

                        if (unpaidCount == 0) {
                            printf("All members have paid this month!\n");
                        }
                    }

                    if (viewChoice == 1) {
                        printf("Members Paid: %d / %d\n",
                               paidCount, count);

                        printf("Total Expected Collection: %.2f\n",
                               totalExpected);

                        printf("Total Collected This Month: %.2f\n",
                               totalCollected);

                        printf("Pending Balance Amount: %.2f\n",
                               totalExpected - totalCollected);
                    }
                }
                break;
            }

            case 4: {
                printf("Exiting Savings Group (Chitty) Tracker. Goodbye!\n");
                break;
            }

            default: {
                printf("Invalid choice! Please enter 1 to 4.\n");
                break;
            }
        }
    }

    return 0;
}
