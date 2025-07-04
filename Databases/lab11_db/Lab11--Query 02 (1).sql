--Query 1
SELECT CustomerID, CustomerName, CustomerAddress
FROM Customer_T
WHERE CustomerCity IN (SELECT CustomerCity
						FROM Customer_T
						WHERE CustomerName = 'Value Furniture' 
						OR CustomerName = 'Mountain Scenes');


--Query 2
SELECT OrderID
FROM Order_T
WHERE OrderDate IN (SELECT OrderDate
					FROM  Order_T
					WHERE OrderID = 1002)
AND CustomerID IN (SELECT CustomerID
					FROM Order_T
					WHERE OrderID = 1010);

--Query 3
SELECT *
FROM Product_T 
WHERE ProducttStandardPrice = (SELECT MAX (ProducttStandardPrice)
								FROM Product_T);
								
--Query 4
SELECT ProductID , ProductDescription 
FROM Product_T
WHERE ProducttStandardPrice IN (SELECT MIN (ProducttStandardPrice)
								FROM Product_T
								GROUP BY ProductLineID);

--Query 5
SELECT ProductDescription
FROM Product_T
WHERE ProducttStandardPrice > (SELECT AVG (ProducttStandardPrice)
								FROM Product_T)
AND ProductFinsih = 'Natural Ash';

--Query 6
SELECT ProductID , ProductDescription 
FROM Product_T
WHERE ProductID IN (SELECT Product_T.ProductID
					FROM Product_T, OrderLine_T 
					WHERE Product_T.ProductID = OrderLine_T.ProductID
					AND  OrderID IN (1001,1006));

--Query 7
SELECT OrderID, OrderedQuantity
FROM OrderLine_T
WHERE ProductID IN (SELECT Product_T.ProductID
					FROM Product_T, OrderLine_T
					WHERE Product_t.ProductID = OrderLine_T.ProductID
					AND ProductDescription NOT LIKE '%Desk%');

--Query 8
SELECT ProductID, ProductDescription, ProducttStandardPrice
FROM Product_T
WHERE ProductID IN (SELECT Product_T.ProductID
					FROM Product_T, ProductLine_T
					WHERE Product_T.ProductLineID = ProductLine_T.ProductLineID
					AND ProductLineName = 'Cherry Tree');

--Query 9
SELECT CustomerID, CustomerName, CustomerCity
FROM Customer_T
WHERE CustomerID IN (SELECT Customer_T.CustomerID
						FROM Customer_T,Order_T
						WHERE Customer_T.CustomerID = Order_T.CustomerID
						AND OrderID IN (1004,1008,1010));

--Query 10
SELECT CustomerID, CustomerName, CustomerCity
FROM Customer_T
WHERE CustomerID IN (SELECT Customer_T.CustomerID
						FROM Customer_T, Order_T
						WHERE Customer_T.CustomerID = Order_T.CustomerID 
						AND OrderDate BETWEEN '10/21/2010' AND '10/24/2010');

--Query 11
SELECT OrderID, OrderedQuantity
FROM OrderLine_T
WHERE ProductID IN (SELECT OrderLine_T.ProductID
						FROM Product_T, OrderLine_T
						WHERE Product_T.ProductID = OrderLine_T.ProductID
						AND ProductFinsih = 'White Ash');

--Query 12
SELECT DISTINCT OrderID 
FROM OrderLine_T
WHERE ProductID IN (SELECT OrderLine_T.ProductID
					FROM Product_T,OrderLine_T
					WHERE Product_T.ProductID = OrderLine_T.ProductID
					AND ProductDescription LIKE '%Table');

--Query 13
SELECT CustomerID, CustomerName
FROM Customer_T
WHERE CustomerID IN (SELECT Customer_T.CustomerID
						FROM Customer_T, Order_T
						WHERE Customer_T.CustomerID = Order_T.CustomerID
						AND OrderDate != '10/21/2010');

--Query 14
SELECT ProductID, ProductDescription,ProducttStandardPrice
FROM Product_T
WHERE ProducttStandardPrice >ANY (SELECT ProducttStandardPrice
								FROM Product_T
								WHERE ProductDescription LIKE '%Desk%');

--Query 15
SELECT ProductID, ProductDescription, ProductFinsih
FROM Product_T
WHERE ProducttStandardPrice >ALL (SELECT ProducttStandardPrice
									FROM Product_T
									WHERE ProductDescription LIKE '%Desk%');

--Query 16
SELECT OrderID
FROM OrderLine_T
WHERE OrderedQuantity >ALL (SELECT OrderedQuantity
							FROM OrderLine_T
							WHERE OrderID NOT IN (1008,1007,1006));

--Query 17
SELECT CustomerID, CustomerName
FROM Customer_T
WHERE CustomerID IN (SELECT CustomerID
						FROM Order_T, OrderLine_T
						WHERE Order_T.OrderID = OrderLine_T.OrderID 
						AND OrderedQuantity = 10);

--Query 18
SELECT ProductID, ProductFinsih
FROM Product_T
WHERE ProductID IN (SELECT OrderLine_T.ProductID
					FROM Product_T, Order_T, OrderLine_T
					WHERE Order_T.OrderID = OrderLine_T.OrderID
					AND OrderLine_T.ProductID = Product_T.ProductID
					AND OrderDate BETWEEN '10/24/2010' AND '11/05/2010');
--Query 19
UPDATE Project
SET Pname = 'Tax and Accounting'
WHERE Pname = 'Tex.Acc';
--Query 20
UPDATE Project
SET PNO = 'P20', Budget = 30000
WHERE PNO = 'P1';
--Query 21
UPDATE Employee
SET Title = (SELECT Title
				FROM EMPLOYEE
				WHERE Ename = 'Ahmad')
WHERE Ename = 'Mansoor';

--Query 22
UPDATE PAY 
SET Title = 'Developer'
WHERE Title = 'Programmer';

--Query 23
DELETE FROM Employee
WHERE ENO = 'E5';

--Query 24
DELETE FROM Project
WHERE Pname = 'Surveys';

--Query 25
DELETE FROM Employee
WHERE Title = 'Programmer';