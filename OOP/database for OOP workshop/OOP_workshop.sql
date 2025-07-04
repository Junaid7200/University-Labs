CREATE DATABASE OOPSESSION;

--DROP DATABASE OOPSESSION;

USE OOPSESSION;

CREATE TABLE Accounts (

    AccountNumber INT PRIMARY KEY,

    AccountHolderName NVARCHAR(100),

    Balance DECIMAL(18, 2)

);

CREATE TABLE Transactions (

    TransactionID INT PRIMARY KEY,

    AccountNumber INT,

    TransactionDate DATETIME,

    TransactionAmount DECIMAL(18, 2),

    TransactionType NVARCHAR(50),

    FOREIGN KEY (AccountNumber) REFERENCES Accounts(AccountNumber)

);

Select * from Accounts;
Select * from transactions

