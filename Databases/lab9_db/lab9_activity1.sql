CREATE DATABASE LAB_9

DROP DATABASE LAB_9


CREATE TABLE T_Client (
  Client_Number VARCHAR(255) NOT NULL PRIMARY KEY,
  Last_Name VARCHAR(255) NOT NULL,
  First_Name VARCHAR(255),
  Address_1 VARCHAR(255) ,
  Amount_Paid FLOAT ,
  Helper_Number VARCHAR(255),
  CONSTRAINT helper_FK FOREIGN KEY (Helper_Number) REFERENCES T_Helper(Helper_Number)
);


INSERT INTO T_Client (Client_Number, Last_Name, First_Name, Address_1, Amount_Paid, Helper_Number) VALUES
('AB10', 'Alvarez', 'Francine', '23 Robbins', 400.00, '203'),
('BR18', 'Breeton', 'Alex', '345 Levick', 524.00, '203'),
('FE47', 'Ferber', 'Jane', '68 Passmore', 420.00, '205'),
('GM50', 'Gammon', 'Fred', '98 Magee', 560.00, '203'),
('HJ05', 'Heijer', 'Bill', '314 Oakley', 240.00, '203');



--not part of the lab, saw this while googling and practiced here so ignore this please
UPDATE T_Client
SET Helper_Number = NULL
WHERE Client_Number = 'HJ05'



CREATE TABLE T_Helper (
  Helper_Number VARCHAR(255) NOT NULL PRIMARY KEY,
  Last_Name VARCHAR(255) NOT NULL,
  First_Name VARCHAR(255) NOT NULL,
  Hourly_Rate FLOAT NOT NULL
);


INSERT INTO T_Helper (Helper_Number, Last_Name, First_Name, Hourly_Rate) VALUES
('203', 'Martinez', 'Alex', 15.00),
('205', 'Kim', 'Rachel', 15.50);






SELECT *
FROM T_Client
SELECT *
FROM T_Helper
