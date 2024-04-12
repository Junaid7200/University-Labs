-- Query 1
SELECT *
FROM Customer_T , Order_T
Where Customer_T.CustomerID = Order_T.CustomerID;

-- Query 2
SELECT ProductID, ProductDescription , PLT.ProductLineID , ProductLineName
FROM Product_T PT, ProductLine_T PLT
WHERE PT.ProductLineID = PLT.ProductLineID


--Query 3
SELECT *
FROM Product_T PT, OrderLine_T OLT
Where PT.ProductID = OLT.ProductID;

-- Query 4
SELECT *
FROM Order_T OT, OrderLine_T OLT
Where OT.OrderID = OLT.OrderID;

--Query 5
SELECT OrderID, OrderDate
FROM Order_T OT, Customer_T CT
WHERE OT.CustomerID = CT.CustomerID AND CT.CustomerName = 'Contempary Casuals';

-- Query 6
SELECT CustomerName, CustomerAddress, CustomerCity , OrderID 
FROM Order_T OT, Customer_T CT
WHERE OT.CustomerID = CT.CustomerID AND OrderID IN (1004, 1007, 1003)

-- Query 7
SELECT CustomerName, CustomerAddress, CustomerCity , OrderID 
FROM Order_T OT, Customer_T CT
WHERE OT.CustomerID = CT.CustomerID AND OrderID > 1003 AND OrderID < 1009;

-- Query 8
SELECT ProductDescription, ProductID, ProductStandardPrice , ProductLineName 
FROM Product_T PT, ProductLine_T PLT
WHERE PT.ProductLineID = PLT.ProductLineID AND ProductDescription LIKE '%desk%'

-- Query 9
SELECT ProductLineName , MAX(ProductStandardPrice) AS [MAX PRICE], MIN(ProductStandardPrice) AS [MIN PRICE], AVG(ProductStandardPrice) AS [AVG PRICE]  
FROM Product_T PT, ProductLine_T PLT
WHERE PT.ProductLineID = PLT.ProductLineID 
GROUP BY ProductLineName 

-- Query 10
SELECT OT.OrderID, OrderedQuantity, ProductDescription
FROM Order_T OT, OrderLine_T OLT,  Product_T PT
WHERE OT.OrderID = OLT.OrderID AND PT.ProductID = OLT.ProductID AND ProductDescription LIKE '%Table%'

-- Query 11
SELECT OrderID, OrderedQuantity , ProductDescription , ProductFinish
FROM  OrderLine_T OLT , Product_T PT
WHERE PT.ProductID = OLT.ProductID AND ProductFinish LIKE '%natural ash%'

-- Query 12
SELECT OrderedQuantity, OT.OrderID, CustomerName
FROM Customer_T CT, Order_T OT, OrderLine_T OLT
WHERE OT.OrderID = OLT.OrderID AND OT.CustomerID = CT.CustomerID AND CustomerName IN ('Contempary Casuals', 'Value Furniture', 'Impressions')

-- Query 13
SELECT OT.OrderDate, CT.CustomerID, ProductDescription
FROM Order_T OT, Customer_T CT, Product_T PT , OrderLine_T OLT
WHERE PT.ProductID = OLT.ProductID AND OT.OrderID = OLT.OrderID AND OT.CustomerID = CT.CustomerID AND ProductDescription IN ('End Table', 'Coffee Table', 'WriterS Desk')

-- Query 14
SELECT ProductDescription, PT.ProductID, OrderID, OrderedQuantity , ProductLineName
FROM Product_T PT, OrderLine_T OLT, ProductLine_T PLT
WHERE PT.ProductLineID = PLT.ProductLineID AND PT.ProductID = OLT.ProductID AND ProductLineName = 'Cherry Tree'

-- Query 15
SELECT OT.OrderID, OrderDate, ProductDescription
FROM Order_T OT, OrderLine_T OLT,  Product_T PT
WHERE OT.OrderID = OLT.OrderID AND PT.ProductID = OLT.ProductID AND ProductDescription LIKE '%Table%'

-- Query 16
SELECT CT.CustomerID, CustomerName , ProductDescription
FROM Customer_T CT, Order_T OT, OrderLine_T OLT, Product_T PT
WHERE PT.ProductID = OLT.ProductID AND OT.OrderID = OLT.OrderID AND OT.CustomerID = CT.CustomerID AND ProductDescription LIKE '%desk'

-- Query 17

SELECT PT.ProductID, ProductDescription, CustomerName
FROM Customer_T CT, Order_T OT, OrderLine_T OLT, Product_T PT
WHERE PT.ProductID = OLT.ProductID AND OT.OrderID = OLT.OrderID AND OT.CustomerID = CT.CustomerID AND CustomerName ='Contempary Casuals';

-- Query 18

SELECT CT.CustomerID, CustomerName , PT.ProductID, ProductDescription , ProductLineName
FROM Customer_T CT, Order_T OT, OrderLine_T OLT, Product_T PT , ProductLine_T PLT
WHERE PLT.ProductLineID = PT.ProductLineID AND  PT.ProductID = OLT.ProductID AND OLT.OrderID = OT.OrderID AND OT.CustomerID = CT.CustomerID AND ProductLineName = 'Scandinavia'