CREATE DATABASE JUNA_1167

DROP DATABASE JUNA_1167




CREATE TABLE EMPLOYEE (
    ENO VARCHAR (50) NOT NULL,
    Ename VARCHAR(50) NOT NULL,
    Title VARCHAR(50) NOT NULL,
    City VARCHAR(50) NOT NULL,
	CONSTRAINT e_FR FOREIGN KEY (Title) REFERENCES PAY (Title),
	CONSTRAINT ENO PRIMARY KEY (ENO)


);


CREATE TABLE PROJECT (
    PNO VARCHAR (50) NOT NULL,
    Pname VARCHAR(50) NOT NULL,
    Budget DECIMAL NOT NULL,
	CONSTRAINT PNO PRIMARY KEY (PNO)
);



INSERT INTO EMPLOYEE (ENO, Ename, Title, City)
VALUES ('E1', 'Ali', 'Engineer', 'Lahore'),
('E2', 'Ahmad', 'Analyst', 'Lahore'),
('E3', 'Waqas', 'Engineer', 'Faisalabad'),
('E4', 'Abdullah', 'Programmer', 'Multan'),
('E5', 'Mansoor', 'Programmer', 'Lahore'),
('E6', 'Shehraz', 'Analyst', 'Lahore'),
('E7', 'Khubab', 'Engineer', 'Faisalabad'),
('E8', 'Faraz', 'Engineer', 'Faisalabad');



INSERT INTO PROJECT (PNO, Pname, Budget)
VALUES ('P1', 'Surveys', 150000),
('P2','Tex Acc', 135000),
('P3','C++', 250000),
('P4','Database', 310000);









-- Create the ASG table
CREATE TABLE ASG (
    ENO VARCHAR (50) NOT NULL,
    PNO VARCHAR (50) NOT NULL,
    Resp VARCHAR(50) NOT NULL,

	CONSTRAINT ASG_PR PRIMARY KEY (ENO,PNO),
	CONSTRAINT ASD_FR FOREIGN KEY (ENO) REFERENCES EMPLOYEE (ENO),
	CONSTRAINT ASG_FR FOREIGN KEY (PNO) REFERENCES PROJECT (PNO)
);


-- Create the PAY table
CREATE TABLE PAY (
    Title VARCHAR(50) NOT NULL,
    Sal DECIMAL(10,2) NOT NULL,

	CONSTRAINT Title PRIMARY KEY (Title)
	
);




INSERT INTO ASG (ENO, PNO, Resp)
VALUES ('E1', 'P1', 'Management'),
('E2', 'P1', 'Analysis'),
('E2', 'P2', 'Analysis'),
('E3', 'P3', 'Coding'),
('E3', 'P4', 'Management'),
('E6', 'P2', 'Coding'),
('E8', 'P1', 'Analysis');


INSERT INTO PAY ( Title, Sal)
VALUES ( 'Analyst', 48000),
( 'Engineer', 20000),
( 'Programmer', 55000);




SELECT * FROM EMPLOYEE;
SELECT * FROM PROJECT;
SELECT * FROM ASG;
SELECT * FROM PAY;


SELECT COUNT(*) as FaisalabadiEngineers
FROM EMPLOYEE
GROUP BY City
HAVING City = 'Faisalabad';

SELECT COUNT(*)
FROM ASG
GROUP BY Resp
HAVING Resp = 'Analysis';

select Ename
from EMPLOYEE
where ENO = 'E2'
or ENO = 'E6'
AND City = 'Lahore';

SELECT COUNT(*) AS NoOfEmployees, PNO
FROM ASG
GROUP BY PNO;



