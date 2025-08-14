CREATE OR ALTER PROCEDURE updateSales2(@p_product_name VARCHAR(200), 
@p_quantity INT)
AS
    DECLARE @v_price FLOAT;
    DECLARE @v_product_code VARCHAR(20);
    DECLARE @v_quantity INT;
BEGIN
    SELECT @v_price = price, @v_product_code = product_code, @v_quantity = quantity_remaining
    FROM products WHERE product_name = @p_product_name;

    IF @v_quantity >= @p_quantity
    BEGIN

        INSERT INTO sales ( order_date, product_code, quantity_ordered, sale_price)
    VALUES
        (cast(getdate() as date), @v_product_code, @p_quantity, @v_price * @p_quantity);

        UPDATE products SET quantity_remaining = (quantity_remaining - @p_quantity) ,
        quantity_sold = (quantity_sold + @p_quantity) WHERE product_code = @v_product_code;

        PRINT('Product sold');
    END
    ELSE
        PRINT('Insufficient quantity!');

END;

EXEC updateSales2 'One Plus Pro', 2;

DROP procedure updateSales2;