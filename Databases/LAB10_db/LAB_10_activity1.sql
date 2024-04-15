--ACTIVITY ONE

SELECT C.*, O.*
FROM Customer C LEFT OUTER JOIN OrderS O ON C.[CustomerIDone] = O.[CustomerIDone];

SELECT * 
FROM Customer C RIGHT OUTER JOIN Orders O ON C.[CustomerIDone] = O.[CustomerIDone];

SELECT *
FROM Orders

SELECT CustomerName, CustomerIDone
FROM CUSTOMER
WHERE CustomerIDone in (SELECT CustomerIDone
						FROM Orders);

SELECT CustomerName, C.CustomerIDone
FROM CUSTOMER C, ORDERS O
WHERE C.CUSTOMERIDONE = O.CUSTOMERIDONE

SELECT ENO, ENAME, SAL FROM EMPLOYEE E, PAY P
WHERE P.Sal>50000;


						
					

--------------Query 1-------------
SELECT *
FROM Customer_T LEFT OUTER JOIN Order_T ON Customer_T.CustomerID=Order_T.CustomerID;

--------------Query 2-------------
SELECT *
FROM Customer_T RIGHT OUTER JOIN Order_T ON Customer_T.CustomerID=Order_T.CustomerID;

--------------Query 3-------------
SELECT *
FROM Product_T LEFT OUTER JOIN OrderLine_T ON Product_T.ProductID=OrderLine_T.ProductID;

--------------Query 4-------------
SELECT *
FROM Order_T RIGHT OUTER JOIN OrderLine_T ON Order_T.OrderID = OrderLine_T.OrderID;

--------------Query 5-------------
SELECT *
FROM Customer_T LEFT OUTER JOIN Order_T ON Customer_T.CustomerID = Order_T.CustomerID;

--------------Query 6-------------
SELECT Customer_T.CustomerName, ORDER_T.CustomerID
FROM Customer_T LEFT OUTER JOIN ORDER_T ON Customer_T.CustomerID = Order_T.CustomerID
WHERE Order_T.OrderID is NULL;

--------------Query 7-------------
SELECT Customer_T.CustomerName, ORDER_T.CustomerID
FROM Customer_T LEFT OUTER JOIN ORDER_T ON Customer_T.CustomerID = Order_T.CustomerID
WHERE Order_T.OrderID IS NOT NULL;

--------------Query 8-------------
INSERT INTO ORDER_T
VALUES(1011 , '2010-11-6' , null) , (1012 , '2010-11-6' , null);

SELECT * 
FROM Customer_T RIGHT OUTER JOIN Order_T ON Customer_T.CustomerID = Order_T.CustomerID;

--------------Query 9-------------
SELECT * 
FROM Product_T RIGHT OUTER JOIN OrderLine_T ON Product_T.ProductID = ORDERLine_T.ProductID;

--------------Query 10
INSERT INTO ORDER_T
VALUES(1013 , '2010-11-6' , null) , (1014 , '2010-11-6' , null);

INSERT INTO ORDERLine_T
VALUES(1013 , 5 , null) , (1014 , 7 , null);

SELECT * 
FROM ORDER_T RIGHT OUTER JOIN OrderLine_T ON ORDER_T.OrderID = ORDERLine_T.OrderID;

--------------Query 11-------------
Select * 
From Customer_T
FULL OUTER JOIN ORDER_T
ON Customer_T.CustomerID = ORDER_T.CustomerID;


