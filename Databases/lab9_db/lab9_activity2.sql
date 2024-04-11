--query1 UNION
SELECT Amount_Paid
FROM T_Client
UNION
SELECT Hourly_Rate
FROM T_Helper


SELECT First_Name
FROM T_Client
UNION
SELECT First_Name
FROM T_Helper

--query1 union all
SELECT  Helper_Number
FROM T_Client
UNION ALL
SELECT Helper_Number
FROM T_Helper

SELECT First_Name
FROM T_Client
UNION ALL
SELECT First_Name
FROM T_Helper



--query2 INTERSECT
SELECT First_Name
FROM T_Client
INTERSECT
SELECT First_Name
FROM T_Helper


SELECT  Helper_Number
FROM T_Client
INTERSECT
SELECT Helper_Number
FROM T_Helper

--query3 MINUS
SELECT  Helper_Number
FROM T_Client
EXCEPT
SELECT Helper_Number
FROM T_Helper


SELECT  First_Name
FROM T_Client
EXCEPT
SELECT First_Name
FROM T_Helper

--query4 cartesian product
SELECT *
FROM T_Client, T_Helper


SELECT C.First_Name, H.First_Name
FROM T_Client C, T_Helper H
