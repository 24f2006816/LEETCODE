class Cashier:

    def __init__(self, n, discount, products, prices):
        self.n = n
        self.discount = discount
        self.count = 0
        self.price = dict(zip(products, prices))

    def getBill(self, product, amount):
        self.count += 1

        total = 0
        for p, a in zip(product, amount):
            total += self.price[p] * a

        if self.count % self.n == 0:
            total = total * (100.0 - self.discount) / 100.0

        return total