CREATE DATABASE ACTIVITY2_LAB_8

CREATE TABLE Customer_T
	(CustomerID   INTEGER NOT NULL,
	 CustomerName  VARCHAR (100)NOT NULL,
	 CustomerAddress  VARCHAR (100),
	 CustomerCity     VARCHAR (100),
	 CustomerState    VARCHAR (100),
	 CustomerPostalCode    VARCHAR (100),
	 CONSTRAINT customer_pk Primary Key (CustomerID)
	 ); 

CREATE TABLE Order_T
	(OrderID   INTEGER NOT NULL,
	 OrderDate   VARCHAR (100),
	 CustomerID  INTEGER NOT NULL,
CONSTRAINT order_pk Primary Key (OrderID),
CONSTRAINT order_fk Foreign Key (CustomerID) REFERENCES Customer_T(CustomerID)
    );

CREATE TABLE ProductLine_T
   (ProductLineID   INTEGER NOT NULL,
    ProductLineName  VARCHAR (100),
CONSTRAINT productline_pk Primary Key (ProductLineID)
	);

CREATE TABLE Product_T
   (ProductID    INTEGER NOT NULL,
    ProductDescription   VARCHAR (100),
	ProductFinish  VARCHAR (100),
	ProductStandardPrice   FLOAT,
	ProductLineID   INTEGER NOT NULL,
CONSTRAINT product_pk Primary Key (ProductID),
CONSTRAINT product_fk Foreign Key (ProductLineID) REFERENCES ProductLine_T(ProductLineID)
	);

CREATE TABLE OrderLine_T
	(OrderID    INTEGER NOT NULL,
	 ProductID   INTEGER NOT NULL,
	 OrderedQuantity INTEGER,
CONSTRAINT orderline_ck PRIMARY KEY (OrderID, ProductID),
CONSTRAINT orderline_ofk FOREIGN KEY (OrderID) REFERENCES Order_T(OrderID),
CONSTRAINT oderline_pfk FOREIGN KEY (ProductID) REFERENCES Product_T(ProductID)
	);

SELECT * FROM Customer_T;
SELECT * FROM Order_T;
SELECT * FROM ProductLine_T;
SELECT * FROM Product_T;
SELECT * FROM OrderLine_T;


INSERT INTO Customer_T
VALUES (1, 'Contempary Casuals','1355 Hines Bvid','Gainesville','FL',326012871),
       (2,'Value Furniture','15145 S.W. 17th St.','Plano','TX',750947743),
	   (3,'Home Furnishings','1900 Allard Ave.','Albany','NY',122091125),
	   (4,'Eastern Furniture','1925 Beltline Rd.','Carteret','NJ',070083188),
	   (5,'Impressions','5585 Westcott Ct.','Sacramento','CA',942064056),
	   (6,'Furniture Gallery','325 Flatiron Dr.','Boulder','CO',805144432),
	   (7,'Period Furniture','394 Rainbow Dr.','Seattle','WA',979545589),
	   (8,'California Classics','816 Peach Rd.','Santa Clara','CA',969157754),
	   (9,'M and H Casual Furniture','3709 First Street','Clearwater','FL',346202314),
	   (10,'Seminole Interiors','2400 Rocky Point Dr.','Seminole','FL',346464423),
	   (11,'American Euro Lifestyles','2424 Missouri Ave N.','Prospect Park','NJ',075085621),
	   (12,'Battle Creek Furniture','345 Capitol Ave.SW','Battle Creek','MI',490153401),
	   (13,'Heritage Furnishings','66789 College Ave.','Carlisle','PA',170138834),
	   (14,'Kaneohe Homes','112 Kiowai St.','Kaneohe','HI',967442537),
	   (15,'Mountain Scenes','4132 Main Street','Ogden','UT',844034432);

INSERT INTO Order_T
VALUES (1001,'10/21/2010',1),
	   (1002,'10/21/2010',8),
	   (1003,'10/22/2010',15),
	   (1004,'10/22/2010',5),
	   (1005,'10/24/2010',3),
	   (1006,'10/24/2010',2),
	   (1007,'10/27/2010',11),
	   (1008,'10/30/2010',12),
	   (1009,'11/5/2010',4),
	   (1010,'11/5/2010',1);

INSERT INTO ProductLine_T
VALUES (1,'Cherry Tree'),
       (2,'Scandinavia'),
	   (3,'Country Look');

INSERT INTO Product_T
VALUES (1,'End Table','Cherry',175.00,1),
	   (2,'Coffee Table','Natural Ash',200.00,2),
	   (3,'Computer Desk','Natural Ash',375.00,2),
	   (4,'Entertainment Center','Natural Maple',650.00,3),
	   (5,'Computer Desk','Walnut',250.00,3),
	   (6,'8-Drawer Desk','White Ash',750.00,2),
	   (7,'Dining Table','Natural Ash',800.00,2),
	   (8,'Writers Desk','Cherry',325.00,1);

INSERT INTO OrderLine_T
VALUES (1001,1,2),
       (1001,2,2),
	   (1001,4,1),
	   (1002,3,5),
	   (1003,3,3),
	   (1004,6,2),
	   (1004,8,2),
	   (1005,4,4),
	   (1006,4,1),
	   (1006,5,2),
	   (1006,7,2),
	   (1007,1,3),
	   (1007,2,2),
	   (1008,3,3),
	   (1008,8,3),
	   (1009,4,2),
	   (1009,7,3),
	   (1010,8,10);

-- Question 3

-- Query 1 
SELECT
    CustomerID,
    COUNT(*) AS TotalOrders
FROM Order_T
GROUP BY CustomerID
HAVING COUNT(*) > 2;


--Query 2

SELECT ProductID,
       COUNT(*) AS Poducts,
	   AVG(ProductStandardPrice) AS [Average Standard Price]
FROM Product_T
GROUP BY ProductID
HAVING AVG(ProductStandardPrice) < 300;

--Query 3

SELECT ProductLineID,
	   MAX(ProductStandardPrice) AS [Max Price],
	   MIN(ProductStandardPrice) AS [Min Price]
FROM Product_T
GROUP BY ProductLineID;

--Query 4

SELECT ProductID,
	   OrderID,
	   Count (*) AS [Number of Orders]
FROM OrderLine_T
GROUP BY ProductID, OrderID;

-- Query 5

SELECT ProductFinish,
		ProductLineID,
		COUNT (*) AS [Number of Products]
FROM Product_T
GROUP BY ProductFinish,ProductLineID;




