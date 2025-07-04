CREATE TABLE Customer (
  CustomerIDone INT NOT NULL,
  CustomerName VARCHAR(255) NOT NULL,
  CustomerAddress VARCHAR(255) NOT NULL,
  CustomerCity VARCHAR(255) NOT NULL,
  CustomerState VARCHAR(255) NOT NULL,
  CustomerPostalCode VARCHAR(255) NOT NULL,
  CONSTRAINT CustomerID PRIMARY KEY(CustomerIDone)
);

INSERT INTO Customer (CustomerIDone, CustomerName, CustomerAddress, CustomerCity, CustomerState, CustomerPostalCode)
VALUES
  (1, 'Contemporary Casuals', '1355 S Hines Blvd', 'Gainesville', 'FL', '326012871'),
  (2, 'Value Furniture', '15145 S.W. 17th St.', 'Plano', 'TX', '750947743'),
  (3, 'Home Fumishings', '1900 Allard Ave', 'Albany', 'NY', '122091125'),
  (4, 'Eartem Furniture', '1925 Belline Rd.', 'Carteret', 'NJ', '070063188'),
  (5, 'Impressions', '5525 Westcott Ct.', 'Sacramento', 'CA', '942064056'),
  (6, 'Fumiture Gallery', '325 Flatiron Dr.', 'Boulder', 'CO', '805144432'),
  (7, 'Period Fumitare', '394 Rainbow Dr.', 'Seattle', 'WA', '979545589'),
  (8, 'California Classics', '816 Peach Rd.', 'Santa Clara', 'CA', '969157754'),
  (9, 'Fumiture', '3709 First Street', 'Gearwater', 'FL', '346302314'),
  (10, 'Seminole Interiors', '2400 Rocky Paint Dr.', 'Seminole', 'FL', '346464423'),
  (11, 'American Euro Lifestyles', '2424 Missouri Ave N.', 'Prospect Park', 'NJ', '075065621'),
  (12, 'Battle Creek Furniture', '345 Capitol Ave. SW', 'Battle Creek', 'MI', '490153401'),
  (13, 'Heritage Fumishings', '66789 College Ave.', 'Carlisle', 'PA', '170138834'),
  (14, 'Kaneohe Homes', '112 Kiowa St.', 'Kaneohe', 'HI', '967442537'),
  (15, 'Mountain Scenes', '4132 Main Street', 'Ogden', 'UT', '844034432');


  CREATE TABLE Orders (
  OrderID INT NOT NULL,
  OrderDate DATE NOT NULL,
  CustomerIDone INT NOT NULL,
  CONSTRAINT OrderID PRIMARY KEY(OrderID),
  CONSTRAINT CustomerIDone FOREIGN KEY (CustomerIDone) REFERENCES Customer (CustomerIDone)
);

INSERT INTO Orders (OrderID, OrderDate, CustomerIDone)
VALUES
  (1001, '2010-10-21', 1),
  (1002, '2010-10-21', 2),
  (1003, '2010-10-22', 15),
  (1004, '2010-10-22', 5),
  (1005, '2010-10-24', 3),
  (1006, '2010-10-24', 2),
  (1007, '2010-10-27', 11),
  (1008, '2010-10-30', 2),
  (1009, '2010-11-05', 4),
  (1010, '2010-11-05', 1);




  CREATE TABLE Product (
  ProductID INT NOT NULL,
  ProductDescription VARCHAR(255) NOT NULL,
  ProductFinish VARCHAR(255) NOT NULL,
  ProductStandardPrice DECIMAL(10, 2) NOT NULL,
  ProductLineID INT
  CONSTRAINT ProductID PRIMARY KEY(ProductID),
  CONSTRAINT PL_FK FOREIGN KEY (ProductLineID) REFERENCES ProductLine (ProductLineID)
);

INSERT INTO Product 
VALUES
  (1, 'End Table', 'Cherry', 175.00,1),
  (2, 'Coffee Table', 'Natural Ash', 200.00,2),
  (3, 'Computer Desk', 'Natural Ash', 375.00,2 ),
  (4, 'Entertainment Center', 'Natural Maple', 650.00,3),
  (5, 'Writers Desk', 'Cherry', 325.00, 3),
  (6, '8-Drawer Desk', 'White Ash', 750.00, 2),
  (7, 'Dining Table', 'Natural Ash', 800.00, 2),
  (8, 'Computer Desk', 'Walnut', 250.00, 1);



  CREATE TABLE OrderLine (
  OrderID INT NOT NULL,
  ProductID INT NOT NULL,
  OrderedQuantity INT NOT NULL,
  PRIMARY KEY (OrderID, ProductID),
  CONSTRAINT order_fk foreign key (OrderID) references Orders (OrderID),
  CONSTRAINT product_fk foreign key (ProductID) references Product (ProductID)
);

INSERT INTO OrderLine (OrderID, ProductID, OrderedQuantity)
VALUES
  (1001, 1, 2),
  (1001, 2, 2),
  (1001, 4, 1),
  (1002, 3, 5),
  (1003, 3, 3),
  (1004, 6, 2),
  (1004, 1, 2),
  (1005, 4, 4),
  (1006, 4, 1),
  (1006, 5, 2),
  (1006, 7, 2),
  (1007, 1, 3),
  (1007, 2, 2),
  (1001, 3, 3),
  (1008, 8, 3),
  (1009, 4, 2),
  (1009, 7, 3),
  (1010, 1, 10);




  CREATE TABLE ProductLine (
  ProductLineID INT NOT NULL,
  ProductLineName VARCHAR(255) NOT NULL,
  CONSTRAINT ProductLineID PRIMARY KEY(ProductLineID),
);

INSERT INTO ProductLine (ProductLineID, ProductLineName)
VALUES
  (1, 'Cherry Tree'),
  (2, 'Scandinavia'),
  (3, 'Country Look');


  SELECT * FROM Customer;
  SELECT * FROM Product;
  SELECT * FROM Orders;
  SELECT * FROM OrderLine;
  SELECT * FROM ProductLine;












-- Query 1
SELECT *
FROM Customer C, Orders O
Where C.CustomerIDone = O.CustomerIDone;

-- Query 2
SELECT ProductID, ProductDescription , PLT.ProductLineID , ProductLineName
FROM Product PT, ProductLine PLT
WHERE PT.ProductLineID = PLT.ProductLineID


--Query 3
SELECT *
FROM Product PT, OrderLine OLT
Where PT.ProductID = OLT.ProductID;

-- Query 4
SELECT *
FROM Orders OT, OrderLine OLT
Where OT.OrderID = OLT.OrderID;

--Query 5
SELECT OrderID, OrderDate
FROM Orders O, Customer C
WHERE O.CustomerIDone = C.CustomerIDone AND C.CustomerName = 'Contempary Casuals';

-- Query 6
SELECT CustomerName, CustomerAddress, CustomerCity , OrderID 
FROM Orders O, Customer C
WHERE O.CustomerIDone = C.CustomerIDone AND OrderID IN (1004, 1007, 1003)

-- Query 7
SELECT CustomerName, CustomerAddress, CustomerCity , OrderID 
FROM Orders O, Customer C
WHERE O.CustomerIDone = C.CustomerIDone AND OrderID > 1003 AND OrderID < 1009;

-- Query 8
SELECT ProductDescription, ProductID, ProductStandardPrice , ProductLineName 
FROM Product PT, ProductLine PLT
WHERE PT.ProductLineID = PLT.ProductLineID AND ProductDescription LIKE '%desk%'

-- Query 9
SELECT ProductLineName , MAX(ProductStandardPrice) AS [MAX PRICE], MIN(ProductStandardPrice) AS [MIN PRICE], AVG(ProductStandardPrice) AS [AVG PRICE]  
FROM Product PT, ProductLine PLT
WHERE PT.ProductLineID = PLT.ProductLineID 
GROUP BY ProductLineName 

-- Query 10
SELECT OT.OrderID, OrderedQuantity, ProductDescription
FROM Orders OT, OrderLine OLT,  Product PT
WHERE OT.OrderID = OLT.OrderID AND PT.ProductID = OLT.ProductID AND ProductDescription LIKE '%Table%'

-- Query 11
SELECT OrderID, OrderedQuantity , ProductDescription , ProductFinish
FROM  OrderLine OLT , Product PT
WHERE PT.ProductID = OLT.ProductID AND ProductFinish LIKE '%natural ash%'

-- Query 12
SELECT OrderedQuantity, OT.OrderID, CustomerName
FROM Customer C, Orders OT, OrderLine OLT
WHERE OT.OrderID = OLT.OrderID AND OT.CustomerIDone = C.CustomerIDone AND CustomerName IN ('Contempary Casuals', 'Value Furniture', 'Impressions')

-- Query 13
SELECT OT.OrderDate, C.CustomerIDone, ProductDescription
FROM Orders OT, Customer C, Product PT , OrderLine OLT
WHERE PT.ProductID = OLT.ProductID AND OT.OrderID = OLT.OrderID AND OT.CustomerIDone = C.CustomerIDone AND ProductDescription IN ('End Table', 'Coffee Table', 'WriterS Desk')

-- Query 14
SELECT ProductDescription, PT.ProductID, OrderID, OrderedQuantity , ProductLineName
FROM Product PT, OrderLine OLT, ProductLine PLT
WHERE PT.ProductLineID = PLT.ProductLineID AND PT.ProductID = OLT.ProductID AND ProductLineName = 'Cherry Tree'

-- Query 15
SELECT OT.OrderID, OrderDate, ProductDescription
FROM Orders OT, OrderLine OLT,  Product PT
WHERE OT.OrderID = OLT.OrderID AND PT.ProductID = OLT.ProductID AND ProductDescription LIKE '%Table%'

-- Query 16
SELECT C.CustomerIDone, CustomerName , ProductDescription
FROM Customer C, Orders OT, OrderLine OLT, Product PT
WHERE PT.ProductID = OLT.ProductID AND OT.OrderID = OLT.OrderID AND OT.CustomerIDone = C.CustomerIDone AND ProductDescription LIKE '%desk'

-- Query 17

SELECT PT.ProductID, ProductDescription, CustomerName
FROM Customer C, Orders OT, OrderLine OLT, Product PT
WHERE PT.ProductID = OLT.ProductID AND OT.OrderID = OLT.OrderID AND OT.CustomerIDone = C.CustomerIDone AND CustomerName ='Contempary Casuals';

-- Query 18

SELECT C.CustomerIDone, CustomerName , PT.ProductID, ProductDescription , ProductLineName
FROM Customer C, Orders OT, OrderLine OLT, Product PT , ProductLine PLT
WHERE PLT.ProductLineID = PT.ProductLineID AND  PT.ProductID = OLT.ProductID AND OLT.OrderID = OT.OrderID AND OT.CustomerIDone = C.CustomerIDone AND ProductLineName = 'Scandinavia'