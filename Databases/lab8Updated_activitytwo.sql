--query 1
SELECT COUNT(*) AS num_engineers
FROM EMPLOYEE
WHERE City = 'Faisalabad'
AND Title = 'Engineer';



--query 2
SELECT MAX(Sal) AS max_salary,
       MIN(Sal) AS min_salary,
       AVG(Sal) AS avg_salary
FROM PAY;


--query 3
SELECT MAX(Budget) AS max_budget,
       MIN(Budget) AS min_budget,
       AVG(Budget) AS avg_budget
FROM PROJECT;


--query 4
SELECT COUNT(*) AS num_employees
FROM EMPLOYEE
WHERE City = 'Lahore';


--query 5
SELECT COUNT(*) AS num_analysts
FROM ASG
WHERE Resp = 'Analysis';



--query 6
SELECT Ename
FROM EMPLOYEE
WHERE ENO IN ('E2', 'E6')
AND City = 'Lahore';


--query 7
SELECT City, COUNT(*) AS num_employees
FROM EMPLOYEE
GROUP BY City;



--query 8
SELECT PNO, COUNT(*) AS num_employees
FROM ASG
GROUP BY PNO;
