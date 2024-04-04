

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
  ProductLine VARCHAR(255) NOT NULL
  CONSTRAINT ProductID PRIMARY KEY(ProductID),
  CONSTRAINT PL_FK FOREIGN KEY (ProductLine) REFERENCES ProductLine (ProductLineID)
);

INSERT INTO Product (ProductID, ProductDescription, ProductFinish, ProductStandardPrice, ProductLine)
VALUES
  (1, 'End Table', 'Cherry', 175.00, 'Contemporary Casuals'),
  (2, 'Coffee Table', 'Natural Ash', 200.00, 'Value Furniture'),
  (3, 'Computer Desk', 'Natural Ash', 375.00, 'Home Furnishings'),
  (4, 'Entertainment Center', 'Natural Maple', 650.00, 'Eartem Furniture'),
  (5, 'Writers Desk', 'Cherry', 325.00, 'Impressions'),
  (6, '8-Drawer Desk', 'White Ash', 750.00, 'Fumiture Gallery'),
  (7, 'Dining Table', 'Natural Ash', 800.00, 'Period Fumitare'),
  (8, 'Computer Desk', 'Walnut', 250.00, 'California Classics');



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