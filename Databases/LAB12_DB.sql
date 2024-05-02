--------------------------------ACTIVITY 1------------------------------------

CREATE DATABASE LAB12_DB;

DROP DATABASE LAB12_DB

USE LAB12_DB;


CREATE TABLE Physician_T (
    PhysicianID INT PRIMARY KEY,
    PhysicianName VARCHAR(50),
	Field VARCHAR(10) CHECK (Field IN ('Heart', 'General'))
);


CREATE TABLE Patient_T (
    PatientNumber INT PRIMARY KEY CHECK (PatientNumber > 3000 AND PatientNumber <= 70000),
    PatientName VARCHAR(50),
    City VARCHAR(20) CHECK (City IN ('Faisalabad', 'Lahore', 'Multan')),
    Email VARCHAR(50) CHECK (Email LIKE '%@%.%'),
    PhysicianID INT FOREIGN KEY REFERENCES Physician_T(PhysicianID) ON UPDATE CASCADE ON DELETE SET NULL
);


CREATE TABLE CheckUp_T (
    InvoiceNumber INT PRIMARY KEY,
    PatientNumber INT FOREIGN KEY REFERENCES Patient_T(PatientNumber) ON UPDATE CASCADE ON DELETE CASCADE,
    DateCheck DATE CHECK (DateCheck BETWEEN '2017-01-01' AND '2019-12-31'),
);




INSERT INTO Physician_T (PhysicianID, PhysicianName, Field)
VALUES
    (90001, 'Dr. Waseem', 'Heart'),
    (90002, 'Dr. Aslam',  'General'),
    (90003, 'Dr. Kashif', 'Heart'),
    (90004, 'Dr. Suhail', 'General');



INSERT INTO Patient_T (PatientNumber, PatientName, City, Email, PhysicianID)
VALUES
    (3001, 'Saad Imtiaz', 'Faisalabad', 's@gmail.com', 90001),
    (3002, 'Hassan Irshad', 'Lahore', 'H@hotmail.com', 90002),
    (3003, 'Faizan Manzoor', 'Multan', 'F@gmail.com', 90001),
    (3004, 'Mansoor Ahmad', 'Lahore', 'M@hotmail.com', 90002),
    (3005, 'Ali Basra', 'Faisalabad', 'A@hotmail.com', 90001);



INSERT INTO CheckUp_T (InvoiceNumber, PatientNumber, DateCheck)
VALUES
    (976555, 3001, '2017-10-15' ),
    (976556, 3002, '2017-11-16'),
    (976557, 3003, '2017-09-17'),
    (976558, 3004, '2017-10-20'),
    (976559, 3005, '2017-10-15');



select * from Patient_T
select * from Physician_T
select * from CheckUp_T










--------------------------------ACTIVITY 2------------------------------------


--QUERY 1
UPDATE Patient_T
SET PatientName = 'Ali Ahmad', Email = 'h@gmail.com', PhysicianID = 90004
WHERE PatientName = 'Ali Basra';



--QUERY 2
UPDATE Physician_T
SET PhysicianID = 90007
WHERE PhysicianID = 90001;


--QUERY 3
UPDATE Patient_T
SET City = (SELECT City FROM Patient_T WHERE PatientNumber = 3005)
WHERE Email = 'f@gmail.com';


--QUERY 4
BEGIN TRANSACTION;

DELETE FROM Physician_T WHERE PhysicianID = 9002;

ROLLBACK TRANSACTION;  -- Rollback to undo the deletion


--QUERY 5
ALTER TABLE Patient_T
ADD Blood_G VARCHAR(3) CHECK (Blood_G IN ('A+', 'B+'));

--execute alter and then update

UPDATE Patient_T
SET Blood_G = 'A+' WHERE PatientNumber < 3003;

UPDATE Patient_T
SET Blood_G = 'B+' WHERE PatientNumber >= 3003;


--QUERY 6
ALTER TABLE CheckUp_T
ADD PhysicianID INT;

ALTER TABLE CheckUp_T
ADD FOREIGN KEY (PhysicianID) REFERENCES Physician_T(PhysicianID);

UPDATE CheckUp_T
SET PhysicianID = 90001
WHERE PatientNumber IN (3001,3003, 3005)

UPDATE CheckUp_T
SET PhysicianID = 90002
WHERE PatientNumber IN (3002, 3004)


-- QUERY 7
ALTER TABLE Patient_T
ADD CONSTRAINT CK_CityCheck CHECK (City IN ('Faisalabad', 'Lahore', 'Multan', 'Islamabad', 'Karachi'));


--QUERY 8
ALTER TABLE Patient_T
ALTER COLUMN Email VARCHAR(100);


--QUERY 9
ALTER TABLE CheckUp_T
DROP CONSTRAINT CK__CheckUp_T__DateC__534D60F1
--used the constraints table to find that name.........syntax at the end

--QUERY 10
ALTER TABLE Patient_T
ADD CONSTRAINT DF DEFAULT 'Not Provided' FOR City

--QUERY 11
ALTER TABLE CheckUp_T
ADD CONSTRAINT DF_CheckDate DEFAULT GETDATE() FOR DateCheck;


--QUERY 12
CREATE VIEW DrWaseemPatients
AS
SELECT PatientNumber, PatientName, City
FROM Patient_T
WHERE PhysicianID = 90001;


--QUERY 13
SELECT * FROM DrWaseemPatients;

UPDATE DrWaseemPatients
SET City = 'Karachi' WHERE PatientNumber = 3004;


--QUERY 14
DROP VIEW DrWaseemPatients;

CREATE VIEW DrWaseemPatients
AS
SELECT PatientNumber, PatientName, City
FROM Patient_T
WHERE PhysicianID = 90001
WITH CHECK OPTION;


--QUERY 15
CREATE VIEW PatientPhysicianView
AS
SELECT Patient_T.PhysicianID AS PatientPhysicianID, Physician_T.PhysicianID AS PhysicianPhysicianID, PatientNumber, City, Email, PatientName, 
PhysicianName, Field
FROM Patient_T JOIN Physician_T ON Patient_T.PhysicianID = Physician_T.PhysicianID

--QUERY 16
SELECT PatientName
FROM PatientPhysicianView
WHERE PhysicianName = 'Dr. Aslam';


-- QUERY 17
CREATE VIEW AllTablesView
AS
SELECT
    Patient_T.PatientNumber AS PatientNumber,
    Patient_T.PatientName AS PatientName,
    Patient_T.City AS PatientCity,
    Patient_T.Email AS PatientEmail,
    Patient_T.PhysicianID AS PatientPhysicianID,
    Physician_T.PhysicianID AS PhysicianPhysicianID,
    Physician_T.PhysicianName AS PhysicianName,
    Physician_T.Field AS PhysicianField,
    CheckUp_T.InvoiceNumber AS CheckUpInvoiceNumber,
    CheckUp_T.DateCheck AS CheckUpDateCheck
FROM
    Patient_T
JOIN
    Physician_T ON Patient_T.PhysicianID = Physician_T.PhysicianID
JOIN
    CheckUp_T ON Patient_T.PatientNumber = CheckUp_T.PatientNumber;



--used this to find the names that the system assigned to the constraints
select * from sys.check_constraints


