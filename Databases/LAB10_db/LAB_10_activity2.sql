--ACTIVITY TWO


CREATE DATABASE lab_10
--DROP DATABASE lab_10

CREATE TABLE Project
	  (PNO VARCHAR(50) NOT NULL,
	  Pname VARCHAR(50) NOT NULL,
	  Budget NUMERIC(11,0) NOT NULL,
	  CONSTRAINT P_pk PRIMARY KEY (PNO));


INSERT INTO Project
VALUES('P1','Surveys',150000),
('P2','Tex.Acc',135000),
('P3','C++',25000),
('P4','Database',31000);



CREATE TABLE PAY
(
Title VARCHAR(50) NOT NULL,
Sal NUMERIC(11,0),
CONSTRAINT pay_pk PRIMARY KEY (Title));


INSERT INTO PAY
VALUES
('Analyst',48000),
('Engineer',20000),
('Programmer',55000);


CREATE TABLE Employee
(
ENO VARCHAR(50) NOT NULL,
Ename VARCHAR(50) NOT NULL,
Title VARCHAR(50) NOT NULL,
City VARCHAR(50) NOT NULL,
CONSTRAINT Emp_PK PRIMARY KEY (ENO),
	CONSTRAINT Emp_FK FOREIGN KEY (Title) REFERENCES PAY (Title));
INSERT INTO Employee
VALUES
    ('E1','Ali','Engineer','Lahore'),
	('E2','Ahmad','Analyst','Lahore'),
	('E3','Waqas','Engineer','Faisalabad'),
	('E4','Abdullah','Programmer','Multan'),
	('E5','Mansoor','Programmer','Lahore'),
	('E6','Shehraz','Analyst','Lahore'),
	('E7','Khubab','Engineer','Faisalabad'),
	('E8','Faraz','Engineer','Faisalabad');


CREATE TABLE ASG
(
   ENO VARCHAR(50) NOT NULL,
   PNO VARCHAR(50) NOT NULL,
   Resp VARCHAR(50) NOT NULL,
   CONSTRAINT ASG_pk PRIMARY KEY (ENO,PNO)
);
INSERT INTO ASG
VALUES 
    ('E1','P1','Management'),
	('E2','P1','Analysis'),
	('E2','P2','Analysis'),
	('E3','P3','Coding'),
	('E3','P4','Management'),
	('E6','P2','Coding'),
	('E8','P1','Analysis');



ALTER TABLE Employee ADD DateOfJoining DATE;
INSERT INTO Employee (ENO, Ename, Title, City, DateOfJoining)
VALUES
    ('E9', 'Aisha', 'Programmer', 'Karachi', '2022-01-15'),
    ('E10', 'Saad', 'Analyst', 'Lahore', '2021-12-20'),
    ('E11', 'Sana', 'Engineer', 'Karachi', '2022-02-05'),
    ('E12', 'Bilal', 'Programmer', 'Lahore', '2022-03-10'),
    ('E13', 'Zainab', 'Analyst', 'Karachi', '2022-01-30');






INSERT INTO Project 
VALUES
    ('P5', 'Web Development', 80000),
    ('P6', 'Mobile App', 120000),
    ('P7', 'Database Optimization', 60000);

INSERT INTO PAY (Title, Sal)
VALUES
    ('DBA', 60000),
    ('Tester', 30000);


INSERT INTO ASG 
VALUES
    ('E9', 'P5', 'Coding'),
    ('E10', 'P6', 'Testing');



SELECT *
FROM Project;
SELECT *
FROM PAY;
SELECT *
FROM Employee;
SELECT *
FROM ASG;





	--------------Activity 2 Query 12-------------

SELECT ENO, Ename, Sal
FROM Employee  JOIN Pay ON Employee.TITLE = Pay.Title
WHERE pay.Sal > 50000;

--------------Query 13-------------
SELECT RESP
FROM ASG INNER JOIN Employee ON Employee.ENO = ASG.ENO INNER JOIN Project ON Project.PNO = ASG.PNO 
WHERE Project.Pname = 'Surveys' OR Employee.Ename = 'Ali';

--------------Query 14-------------
SELECT Employee.Ename
FROM Employee INNER JOIN ASG ON Employee.ENO = ASG.ENO
INNER JOIN Project  ON Project.PNO = ASG.PNO
WHERE Project.Pname = 'Surveys' AND Employee.Ename = 'Ali';

--------------Query 15-------------
SELECT E.Ename
FROM Employee E LEFT JOIN ASG A ON E.ENO = A.ENO
WHERE A.ENO IS NULL;


--------------Query 16-------------
SELECT Employee.Ename, Employee.TITLE, Pay.Sal
FROM Employee INNER JOIN ASG ON Employee.ENO = ASG.ENO INNER JOIN PAY
ON EMPLOYEE.TITLE = Pay.Title INNER JOIN Project
ON Project.PNO = ASG.PNO
WHERE Project.Pname = 'C++';

--------------Query 17--(A)-------------
SELECT * 
FROM EMPLOYEE  LEFT OUTER JOIN ASG ON EMPLOYEE.ENO = ASG.ENO;

--------------Query 17--(B)-------------
SELECT * 
FROM EMPLOYEE 
RIGHT OUTER JOIN ASG
ON EMPLOYEE.ENO = ASG.ENO;


