//Code for synchronization problem:
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
int account_balance = 1000; // Shared bank account balance
// Function for deposit
void *deposit(void *arg) {
int amount = *(int *)arg;
for (int i = 0; i < 5; i++) { // Perform 5 deposits
int temp = account_balance; // Read balance
usleep(10000); // Simulate delay
temp += amount; // Add deposit amount
account_balance = temp; // Update balance
printf("Deposited %d, New Balance: %d\n", amount, account_balance);
}
return NULL;
}
// Function for withdrawal
void *withdraw(void *arg) {
int amount = *(int *)arg;
for (int i = 0; i < 5; i++) { // Perform 5 withdrawals
int temp = account_balance; // Read balance
usleep(10000); // Simulate delay
if (temp >= amount) { // Check if sufficient balance
temp -= amount; // Deduct withdrawal amount
account_balance = temp; // Update balance
printf("Withdrew %d, New Balance: %d\n", amount, account_balance);
} else {
printf("Withdrawal of %d failed due to insufficient funds.
Balance: %d\n", amount, account_balance);
}
}
return NULL;
}

int main() {
pthread_t t1, t2;
int deposit_amount = 200;
int withdrawal_amount = 150;
// Create threads for deposit and withdrawal
pthread_create(&t1, NULL, deposit, &deposit_amount);
pthread_create(&t2, NULL, withdraw, &withdrawal_amount);
// Wait for threadsto finish
pthread_join(t1, NULL);
pthread_join(t2, NULL);
printf("Final Balance: %d\n", account_balance);
return 0;
}

Code for solution:
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
int account_balance = 1000; // Shared bank account balance
sem_t semaphore; // Semaphore for synchronization
// Function for deposit
void *deposit(void *arg) {
int amount = *(int *)arg;
for (int i = 0; i < 5; i++) { // Perform 5 deposits
sem_wait(&semaphore); // Acquire semaphore
int temp = account_balance; // Read balance
usleep(10000); // Simulate delay
temp += amount; // Add deposit amount
account_balance = temp; // Update balance
printf("Deposited %d, New Balance: %d\n", amount, account_balance); 
sem_post(&semaphore); // Release semaphore
}
return NULL;
}
// Function for withdrawal
void *withdraw(void *arg) {
int amount = *(int *)arg;
for (int i = 0; i < 5; i++) { // Perform 5 withdrawals
sem_wait(&semaphore); // Acquire semaphore
int temp = account_balance; // Read balance
usleep(10000); // Simulate delay
if (temp >= amount) { // Check if sufficient balance
temp -= amount; // Deduct withdrawal amount
account_balance = temp; // Update balance
printf("Withdrew %d, New Balance: %d\n", amount, account_balance);
} else {
printf("Withdrawal of %d failed due to insufficient funds.
Balance: %d\n", amount, account_balance);
}
sem_post(&semaphore); // Release semaphore
}
return NULL;
}

int main() {
pthread_t t1, t2;
int deposit_amount = 200;
int withdrawal_amount = 150;
// Initialize semaphore
sem_init(&semaphore, 0, 1);
// Create threads for deposit and withdrawal
pthread_create(&t1, NULL, deposit, &deposit_amount);
pthread_create(&t2, NULL, withdraw, &withdrawal_amount);
// Wait for threadsto finish
pthread_join(t1, NULL);
pthread_join(t2, NULL);
// Destroy semaphore
sem_destroy(&semaphore);
printf("Final Balance: %d\n", account_balance);
return 0;
}

