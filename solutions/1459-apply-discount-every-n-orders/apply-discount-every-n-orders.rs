use std::collections::HashMap;

struct Cashier {
    price: HashMap<i32, i32>,
    n: i32,
    discount: i32,
    custom_id: i32,
}

impl Cashier {
    fn new(n: i32, discount: i32, products: Vec<i32>, prices: Vec<i32>) -> Self {
        let mut price_map = HashMap::new();
        for i in 0..products.len() {
            price_map.insert(products[i], prices[i]);
        }

        Cashier {
            price: price_map,
            n,
            discount,
            custom_id: 0,
        }
    }

    fn get_bill(&mut self, product: Vec<i32>, amount: Vec<i32>) -> f64 {
        self.custom_id += 1;
        let mut payment = 0.0;

        for i in 0..product.len() {
            let price = self.price.get(&product[i]).unwrap_or(&0);
            payment += (*price as f64) * (amount[i] as f64);
        }

        if self.custom_id % self.n == 0 {
            payment -= payment * (self.discount as f64) / 100.0;
        }

        payment
    }
}