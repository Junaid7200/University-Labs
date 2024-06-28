CREATE DATABASE homeTask_10



CREATE TABLE employees (
EmployeeID int primary key,
EmployeeName varChar(50),
position varChar(50),
salary decimal,
);


select * from employees

UPDATE employees
SET EmployeeID = 34, EmployeeName = 'Jimmy', position = 'organizer', salary = 120000
WHERE EmployeeID = 121