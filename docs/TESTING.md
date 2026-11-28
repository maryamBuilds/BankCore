# Manual test checklist

Run the program from the repository root and verify the following:

1. Create a Savings account with a name containing spaces (for example, `Maryam Khan`). Confirm that it appears correctly in the account list.
2. Create a Checking account and confirm it receives a different account number.
3. Deposit a positive amount and verify that the balance and transaction history update.
4. Withdraw an amount within the available balance. Try withdrawing more than the balance and confirm the operation is rejected.
5. Transfer funds between two accounts. Verify that both balances change by the same amount and that both histories show the transfer.
6. Try transferring to the same account and verify that the operation is rejected.
7. Update an account holder name and annual rate. Restart the application and confirm the changes persist.
8. Apply monthly processing and inspect the monthly adjustment and updated balance.
9. Try closing an account with a non-zero balance (it should be rejected). Bring its balance to zero and close it.
10. Restart the application and verify that closed accounts remain absent while transaction history is retained.

The checklist is manual; it is not an automated test suite.
