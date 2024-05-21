CREATE DATABASE Final_Lab_1211;


---------- Creating Tables ----------

CREATE TABLE Student
(Name VARCHAR(50),
Student_Number INT NOT NULL CHECK (Student_Number >=1 AND Student_Number <=30),
Class INT CHECK (Class >=1),
Major VARCHAR(50) CHECK (Major IN ('CS')),
CONSTRAINT Student_Number_PK PRIMARY KEY(Student_Number));

INSERT INTO Student
VALUES('Smith', 17, 1, 'CS'), ('Brown', 8, 2, 'CS');



CREATE TABLE Course
(Course_Name VARCHAR(50),
Course_Number VARCHAR(50) NOT NULL,
Credit_Hours INT,
Department VARCHAR(50) CHECK (Department IN ('CS', 'Math', 'IT', 'SE')),
CONSTRAINT Course_Number_PK PRIMARY KEY(Course_Number));

INSERT INTO Course
VALUES ('Intro to Computer Science', 'CS1310', 4, 'CS'), ('Data Structures','CS3320', 4, 'CS'), ('Discrete Mathematics', 'MATH2410', 3, 'Math'), ('Database', 'CS3380', 3, 'CS'); 


SELECT * FROM Student;
SELECT * FROM Course;



declare CS cursor for 
select *













CREATE TABLE Section
(Section_Identifier INT NOT NULL,
Course_Number VARCHAR(50),
Semester VARCHAR(50) CHECK (Semester IN ('Fall', 'Spring')), 
Year INT,
Instructor VARCHAR(50),
CONSTRAINT Section_Identifier_PK PRIMARY KEY(Section_Identifier),
CONSTRAINT Course_Number_FK FOREIGN KEY(Course_Number) REFERENCES Course(Course_Number));

INSERT INTO Section
VALUES (85, 'MATH2410', 'Fall', 07, 'King'),
(92, 'CS1310', 'Fall', 07, 'Anderson'),
(102, 'CS3320', 'Spring', 08, 'Knuth'),
(112, 'MATH2410', 'Fall', 08, 'Chang'),
(119, 'CS1310', 'Fall', 08, 'Anderson'),
(135, 'CS3380', 'Fall', 08, 'Stone');

--SELECT * FROM Section;

---------- Question no 2 ----------

-- Q1
ALTER TABLE Student
DROP CONSTRAINT [CK__Student__Class__38996AB5];

-- Q2
CREATE VIEW SectionTable_View AS
SELECT *
FROM SECTION
WHERE semester = 'Fall';

-- Q3
UPDATE Section
SET year = 2004
WHERE semester = 'Fall';

SELECT * FROM Section;

-- Q4
SELECT *
FROM Student
CROSS JOIN Course;

-- Q5
ALTER TABLE Student
ADD GENDER VARCHAR(50) DEFAULT 'MALE';

-- Q6
SELECT *
FROM Course
LEFT OUTER JOIN Section ON Section.Course_Number = Course.Course_Name;

-- Q7
-- Assuming YourTableName is the name of your table
DECLARE Section_cursor CURSOR FOR
SELECT *
FROM Section
WHERE section_identifier >= 100;

--OPEN section_cursor;

-- Q8
SELECT *
FROM Course, Section
WHERE Course.Course_Number = Section.Course_Number
AND Section.Course_Number IS NULL;

-- Q9
ALTER TABLE Student
ADD NewIdentityColumn INT IDENTITY(1,2);

-- Q10
CREATE PROCEDURE Section_Table_View
    @Instructor VARCHAR(50)
AS
BEGIN
    SELECT *
    FROM SECTION
    WHERE Instructor LIKE '%' + @Instructor + '%';
END;
