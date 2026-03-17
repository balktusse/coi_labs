#define FACTORIAL(n) (((n)==0)?1:((n)*FACTORIAL((n)-1)))


int main(){
  printf("%d",FACTORIAL(3));
  return 0;
}
