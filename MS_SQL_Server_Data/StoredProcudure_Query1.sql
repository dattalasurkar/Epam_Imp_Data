CREATE OR ALTER PROCEDURE updateSales
AS
    DECLARE @v_price FLOAT;
    DECLARE @v_product_code VARCHAR(20);
BEGIN
    SELECT @v_price = price, @v_product_code = product_code
    FROM products WHERE product_name = 'iPhone 13 Pro Max';

    INSERT INTO sales ( order_date, product_code, quantity_ordered, sale_price)
VALUES
    (cast(getdate() as date), @v_product_code, 1, @v_price * 1);

    UPDATE products SET quantity_remaining = (quantity_remaining - 1) ,
    quantity_sold = (quantity_sold + 1) WHERE product_code = @v_product_code;

    PRINT('Product sold');
END;

EXEC updateSales;