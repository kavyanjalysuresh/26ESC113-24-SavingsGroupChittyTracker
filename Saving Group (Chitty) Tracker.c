#include <stdio.h>

#define MAX_MEMBERS 50

int main() {
    /* Arrays to store member details (up to 50 records) */
    char names[MAX_MEMBERS][50];
    float monthlyAmount[MAX_MEMBERS];
    int paidStatus[MAX_MEMBERS]; /* 0 = Not Paid, 1 = Paid */
    int count = 0; /* Tracks total added members */
    int choice = 0; /* Stores user menu choice */

    /* Main menu loop repeats until user selects Exit (4) */
    while (choice != 4) {
        printf("\n==========================================\n");
        printf(" SAVINGS GROUP (CHITTY) TRACKER MENU\n");
        printf("==========================================\n");
        printf("1. Add Member\n");
        printf("2. Mark This Month's Payment\n");
        printf("3. View All Members & Collection Summary\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            /* Functionality 1: Add a new chitty member */
            case 1: {
                if (count >= MAX_MEMBERS) {
                    printf("Error: Member list is full (Max %d).\n", MAX_MEMBERS);
                } else {
                    printf("Enter member name: ");
                    scanf(" %49[^\n]", names[count]);
                    printf("Enter monthly contribution amount: ");
                    scanf("%f", &monthlyAmount[count]);
                    paidStatus[count] = 0; /* Default: Not Paid */
                    count++;
                    printf("Member added! Auto-assigned S.No.: %d\n", count);
                }
                break;
            }

            /* Functionality 2: Mark this month's payment by S.No. */
            case 2: {
                if (count == 0) {
                    printf("No members registered yet.\n");
                } else {
                    int sno;
                    printf("Enter member S.No. (1 to %d): ", count);
                    scanf("%d", &sno);

                    if (sno < 1 || sno > count) {
                        printf("Error: S.No. %d does not exist.\n", sno);
                    } else {
                        paidStatus[sno - 1] = 1;
                        printf("Payment marked as Paid for %s (S.No. %d).\n",
                               names[sno - 1], sno);
                    }
                }
                break;
            }

            /* Functionality 3: View all members & collection summary */
            case 3: {
                if (count == 0) {
                    printf("No members to display.\n");
                } else {
                    int i;
                    int paidCount = 0;
                    float totalExpected = 0.0f;
                    float totalCollected = 0.0f;

                    printf("\n%-6s %-24s %-15s %-12s\n",
                           "S.No.", "Member Name", "Monthly Amt", "Status");
                    printf("-----------------------------------------------------------\n");

                    for (i = 0; i < count; i++) {
                        totalExpected += monthlyAmount[i];
                        if (paidStatus[i] == 1) {
                            totalCollected += monthlyAmount[i];
                            paidCount++;
                        }
                        printf("%-6d %-24s %-15.2f %-12s\n",
                               i + 1,
                               names[i],
                               monthlyAmount[i],
                               paidStatus[i] == 1 ? "Paid" : "Not Paid");
                    }

                    /* Add-on: Monthly Chitty Collection Summary */
                    printf("-----------------------------------------------------------\n");
                    printf("Members Paid: %d / %d\n", paidCount, count);
                    printf("Total Expected Collection : %.2f\n", totalExpected);
                    printf("Total Collected This Month: %.2f\n", totalCollected);
                    printf("Pending Balance Amount : %.2f\n",
                           totalExpected - totalCollected);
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
