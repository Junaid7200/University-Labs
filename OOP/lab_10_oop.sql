CREATE DATABASE LAB_10_OOP

CREATE TABLE Students (
studentID int primary key,
studentName varChar(50),
studentAge int,
studentGrade varChar(50)
)
;

INSERT INTO Students (studentID, studentName, studentAge, studentGrade) VALUES (1, 'Junaid', 18, 'A')

SELECT * FROM Students