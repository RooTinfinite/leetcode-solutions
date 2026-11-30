typedef struct {
    int key;
    int val;
    UT_hash_handle hh;
} HashItem;

HashItem* hashFindItem(HashItem** obj, int key) {
    HashItem* pEntry = NULL;
    HASH_FIND_INT(*obj, &key, pEntry);
    return pEntry;
}

bool hashAddItem(HashItem** obj, int key, int val) {
    if (hashFindItem(obj, key)) {
        return false;
    }
    HashItem* pEntry = (HashItem*)malloc(sizeof(HashItem));
    pEntry->key = key;
    pEntry->val = val;
    HASH_ADD_INT(*obj, key, pEntry);
    return true;
}

bool hashSetItem(HashItem** obj, int key, int val) {
    HashItem* pEntry = hashFindItem(obj, key);
    if (!pEntry) {
        return hashAddItem(obj, key, val);
    } else {
        pEntry->val = val;
        return true;
    }
}

int hashGetItem(HashItem** obj, int key, int defaultVal) {
    HashItem* pEntry = hashFindItem(obj, key);
    if (!pEntry) {
        return defaultVal;
    }
    return pEntry->val;
}

void hashFree(HashItem** obj) {
    HashItem *curr = NULL, *tmp = NULL;
    HASH_ITER(hh, *obj, curr, tmp) {
        HASH_DEL(*obj, curr);
        free(curr);
    }
}

typedef struct {
    HashItem* price;
    int n;
    int discount;
    int customId;
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize,
                       int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)malloc(sizeof(Cashier));
    obj->n = n;
    obj->discount = discount;
    obj->customId = 0;
    obj->price = NULL;

    for (int i = 0; i < productsSize && i < pricesSize; i++) {
        hashAddItem(&obj->price, products[i], prices[i]);
    }

    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount,
                      int amountSize) {
    obj->customId++;
    double payment = 0.0;

    for (int i = 0; i < productSize && i < amountSize; i++) {
        int price = hashGetItem(&obj->price, product[i], 0);
        payment += price * amount[i];
    }

    if (obj->customId % obj->n == 0) {
        payment -= payment * obj->discount / 100.0;
    }

    return payment;
}

void cashierFree(Cashier* obj) {
    hashFree(&obj->price);
    free(obj);
}