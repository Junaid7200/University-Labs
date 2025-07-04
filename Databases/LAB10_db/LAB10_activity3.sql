--ACTIVITY THREE...............SUB QUERIES

--------------Query 18-------------
SELECT Ename, TITLE
FROM Employee
WHERE CITY IN
(
SELECT CITY
FROM Employee
WHERE Ename = 'Mansoor');

--------------Query 19-------------
SELECT Employee.Ename
FROM Employee
WHERE TITLE IN
(
SELECT TITLE
FROM Employee
WHERE Ename = 'Waqas'
);

--------------Query 20-------------
SELECT *
FROM Employee
WHERE TITLE IN
(
SELECT TITLE
FROM Employee
WHERE Ename = 'Ali' )
OR Ename = 'Ahmad';

--------------Query 21-------------
SELECT *
FROM EMPLOYEE
WHERE TITLE IN
(
 SELECT TITLE
 FROM Employee
 WHERE Ename = 'Khubab'
)
AND City  = 
(
SELECT City FROM Employee WHERE Ename = 'Waqas');

--------------Query 22-------------
SELECT * 
FROM Project
Where Budget = 
(
Select MIN(Budget) From Project);

--------------Query 23-------------
SELECT * 
FROM Project
Where Budget = 
(
Select MAX(Budget) From Project);

--------------Query 24-------------
SELECT * 
FROM Project
Where Budget > 
(
Select AVG(Budget) From Project);

--------------Query 25-------------
SELECT Ename
FROM Employee,Pay
WHERE Sal =  
(
SELECT MIN(Sal)
FROM Pay);

--------------Query 26-------------
SELECT Pname
FROM Project
WHERE Budget = 
(
SELECT MAX(Budget)
FROM Project);

--------------Query 27-------------
SELECT Ename
FROM Employee
WHERE Title = 'Analyst' OR Title = 'Programmer'
  AND Sal BETWEEN
    (SELECT Sal FROM PAY WHERE Title = 'Analyst')
  AND
    (SELECT Sal FROM PAY WHERE Title = 'Programmer');
