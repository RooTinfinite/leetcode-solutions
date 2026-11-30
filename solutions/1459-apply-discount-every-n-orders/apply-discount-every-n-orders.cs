public class Cashier {
    private Dictionary<int, int> price;
    private int n;
    private int discount;
    private int customId;

    public Cashier(int n, int discount, int[] products, int[] prices) {
        this.n = n;
        this.discount = discount;
        this.customId = 0;
        this.price = new Dictionary<int, int>();

        for (int i = 0; i < products.Length; i++) {
            price[products[i]] = prices[i];
        }
    }

    public double GetBill(int[] product, int[] amount) {
        customId++;
        double payment = 0.0;

        for (int i = 0; i < product.Length; i++) {
            payment += price[product[i]] * amount[i];
        }

        if (customId % n == 0) {
            payment -= payment * discount / 100.0;
        }

        return payment;
    }
}