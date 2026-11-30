var Cashier = function (n, discount, products, prices) {
    this.n = n;
    this.discount = discount;
    this.customId = 0;
    this.price = {};

    for (let i = 0; i < products.length; i++) {
        this.price[products[i]] = prices[i];
    }
};

Cashier.prototype.getBill = function (product, amount) {
    this.customId++;
    let payment = 0.0;

    for (let i = 0; i < product.length; i++) {
        payment += this.price[product[i]] * amount[i];
    }

    if (this.customId % this.n === 0) {
        payment -= (payment * this.discount) / 100.0;
    }

    return payment;
};