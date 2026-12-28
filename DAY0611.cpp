// 1352. Product of the Last K Numbers
class ProductOfNumbers {
public:
    // the problem asks for returing the product of last k numbers that were given in an order
    // therfore we need to store the numbers but since at each request we would need to multiply last k numbers 
    // so we store the multiplication of all numbers in a vector continously using nums.back()*currNum
    // for nums.back() to not give error we start nums with 1 and size 0
    // and any time we get num == 0 the problem becomes we need to make sure that next k numbers sum would be 0
    // but after that we would need correct product of k numbers 
    // therfore after seeing num == 0 we can clear the array and restart by adding 1 and size 0
    // if the req of product comes and if the size is < k then we implicilty return 0 and the problem in general 
    // will not call product if the nums does not have alteast k numbers therefore the condition manages seq with 0's
    // to return the product of last k in a prefix product of array we can do product[size]/product[size-k]
    vector<int>prefixProduct;
    int size;
    ProductOfNumbers() {
        size = 0;
        prefixProduct.push_back(1);
    }
    
    void add(int num) {
        size++;
        if(num == 0){
            prefixProduct.clear();
            size = 0;
            prefixProduct.push_back(1);
        }
        else{
            prefixProduct.push_back(prefixProduct.back()*num);
        }
    }
    
    int getProduct(int k) {
        if( k > size) return 0;
        return prefixProduct[size]/prefixProduct[size-k];
    }
};

/**
 * Your ProductOfNumbers object will be instantiated and called as such:
 * ProductOfNumbers* obj = new ProductOfNumbers();
 * obj->add(num);
 * int param_2 = obj->getProduct(k);
 */