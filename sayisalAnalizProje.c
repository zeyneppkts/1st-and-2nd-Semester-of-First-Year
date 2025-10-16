#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define MAX 100
#define MAX_TOKEN_LEN 32

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PARENTHESIS,
    TOKEN_FUNCTION,
    TOKEN_VARIABLE,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
} TokenType;

typedef struct {
    TokenType type;
    char str[MAX_TOKEN_LEN];  
} Token;

typedef struct {
    Token data[MAX];
    int top;
} TokenStack;

typedef struct {
    Token data[MAX];
    int size;
} TokenQueue;

typedef struct {
    double data[MAX];
    int top;
}DoubleStack;


int islem(void);
void main_menu(void);
void quit(void);

void bisection(void);
void regula_falsi(void);
void newton_raphson(void);
void inverse_mat(void);
void cholesky(void);
void gauss_seidal(void);
void num_diff(void);
void simpsons(void);
void trapezoidal(void);
void gregory_newton(void);

void take_func(char*, TokenQueue*, Token**);
void take_mat(double***, int*);


double determinant( double**, int);
void matcofactor(double**, double**, int, int, int);
void adjoint(double**, double**, int);
void printMatrix(double**, int);

Token* tokenize(const char*,int* );
void initStack(TokenStack*);
int isEmptyStack(TokenStack*);
void pushStack(TokenStack*, Token);
Token popStack(TokenStack*);
Token peekStack(TokenStack*);
void initQueue(TokenQueue*);
void enqueue(TokenQueue* , Token);
void initDoubleStack(DoubleStack* );
void pushDoubleStack(DoubleStack*, double );
double popDoubleStack(DoubleStack*);
int precedence(const char*);
int isLeftAssociative(const char*);
void shuntingYard(Token*, int, TokenQueue*);
double evaluatePostfix(TokenQueue*, double );


int main(){
    int check = 1;

    do{
        check = islem();
    }while(check != 0);

    return 0;
}

int islem(void){
    int choice;


    do{
        main_menu();
        printf("\nYapmak istediginiz islemin numarasini giriniz:\n");
        scanf("%d", &choice);
    
        switch(choice){

            case 0:
                printf("Programdan cikiliyor...\n");
                choice = 0;
                break;
            
            case 1:
                bisection();
                break;
            
            case 2:
                regula_falsi();
                break;
            
            case 3:
                newton_raphson();
                break;
            
            case 4:
                inverse_mat();
                break;
            
            case 5:
                cholesky();
                break;
            
            case 6:
                gauss_seidal();
                break;
            
            case 7:
                num_diff();
                break;
            
            case 8:
                simpsons();
                break;
            
            case 9:
                trapezoidal();
                break;
            
            case 10:
                gregory_newton();
                break;
            
            default:
                printf("0-10 arasi bir sayi girmelisiniz!\n");
        } 
    }while(choice != 0);     

    return 0;
}


void take_func(char* func, TokenQueue* postfix, Token** tokens){
    int token_count;

    while(getchar() != '\n');
    
    printf("Fonksiyonu giriniz (Max 100 char):\n");
    fgets(func, MAX, stdin);
    func[strcspn(func, "\n")] = 0;
    token_count = strlen(func);

   *tokens = tokenize(func, &token_count);

   initQueue(postfix);
   shuntingYard(*tokens, token_count, postfix);
}


void bisection(){

    char func[MAX];
    TokenQueue postfix;
    Token* tokens;
    take_func(func, &postfix, &tokens);

    double start, end, epsilon, mid, start_val, end_val, mid_val;
    int max, n = 1;

    printf("\nBaslangic Noktasi:\n");
    scanf("%lf", &start);

    printf("Bitis Noktasi:\n");
    scanf("%lf", &end);

    printf("Hata degeri (Epsilon):\n");
    scanf("%lf", &epsilon);

    printf("Max Iterasyon:\n");
    scanf("%d", &max);


    while(n < max && ((end - start) / pow(2, n - 1)) > epsilon){
        mid = (start + end) / 2;
        start_val = evaluatePostfix(&postfix, start);
        end_val = evaluatePostfix(&postfix, end);
        mid_val = evaluatePostfix(&postfix, mid);

        printf("\n----------------------------------------\n");
        printf("Start: %f\nEnd: %.4lf\nMid: %.4lf\nf(start): %.4lf\nf(end): %.4lf\nf(mid): %.4lf\nIterasyon: %d\n", start, end, mid, start_val, end_val, mid_val, n);
        printf("----------------------------------------\n");

        if(start_val*mid_val > 0){
            start = mid;
        }else if(end_val *mid_val > 0){
            end = mid;
        }
        n++;
    }

    printf("\n----------------------------------------\n");
    printf("Result: %.4lf\n", mid);
    printf("----------------------------------------\n");

    free(tokens);
}

void regula_falsi(){

    char func[MAX];
    TokenQueue postfix;
    Token* tokens;
    take_func(func, &postfix, &tokens);

    double start, end, epsilon, point, start_val, end_val, point_val;
    int max, n = 1, flag = 0;

    printf("Baslangic Noktasi:\n");
    scanf("%lf", &start);

    printf("Bitis Noktasi:\n");
    scanf("%lf", &end);

    printf("Hata Degeri (Epsilon):\n");
    scanf("%lf", &epsilon);

    printf("Max Iterasyon:\n");
    scanf("%d", &max);

    start_val = evaluatePostfix(&postfix, start);
    end_val = evaluatePostfix(&postfix, end);

    if ((start_val * end_val) >= 0) {
        printf("Fonksiyon degerleri ters isaretli olmali\n");
        free(tokens);
        return;
    }

    while( n <= max && fabs(end - start) > epsilon && !flag){
        point = ((end * start_val) - (start * end_val)) / (start_val - end_val);
        point_val = evaluatePostfix(&postfix, point);

        printf("\n----------------------------------------\n");
        printf("Start: %.4lf\nEnd: %.4lf\nPoint: %.4lf\nf(start): %.4lf\nf(end): %.4lf\nf(point): %.4lf\nIteration: %d\n", start, end, point, start_val, end_val, point_val, n);
        printf("----------------------------------------\n");
        if(fabs(point_val) < epsilon){
            flag = 1;
        }else{
            if(start_val * point_val < 0){
                end = point;
                end_val = point_val;
            }else{
                start = point;
                start_val = point_val;
            }
            n++;
        }
    }

    printf("\n----------------------------------------\n");
    printf("Result: %.4lf\n", point);
    printf("----------------------------------------\n");

    free(tokens);
}

void newton_raphson(){
    char func[MAX];
    TokenQueue postfix;
    Token* tokens;
    take_func(func, &postfix, &tokens);

    double xn, xn1, epsilon, hata, xn_val, xn1_val, xn_diff;
    int max, n = 1;

    printf("xn degeri:\n");
    scanf("%lf", &xn);

    printf("Hata Degeri (Epsilon):\n");
    scanf("%lf", &epsilon);

    printf("Max Iterasyon:\n");
    scanf("%d", &max);

    xn_val = evaluatePostfix(&postfix, xn);
    xn_diff = (evaluatePostfix(&postfix, xn + 0.0001) - evaluatePostfix(&postfix, xn)) / 0.0001;

    hata = fabs(-1 * xn_val / xn_diff);

    while( n < max && hata > epsilon){
        xn1 = xn - (xn_val / xn_diff);

        printf("\n----------------------------------------\n");
        printf("xn: %.4lf\nxn+1: %.4lf\nf(xn): %.4lf\nf'(xn): %.4lf\nIteration: %d\n", xn, xn1, xn_val, xn_diff, n);
        printf("----------------------------------------\n");
        xn = xn1;
        xn_val = evaluatePostfix(&postfix, xn);
        xn_diff = (evaluatePostfix(&postfix, xn + 0.001) - evaluatePostfix(&postfix, xn)) / 0.001;
        hata = fabs(-1* xn_val / xn_diff);
        n++;
    }

    printf("\n----------------------------------------\n");
    printf("Result: %.4lf\n", xn1);
    printf("----------------------------------------\n");

    free(tokens);
}

void inverse_mat(){
    int N, i, j;
    int* ptr = &N;
    double** mat = NULL;
    double** adj = NULL;
    double** inverse = NULL;
    double det;

    take_mat(&mat, ptr);

    adj = (double**)calloc(N, sizeof(double*));
    inverse = (double**)calloc(N, sizeof(double*));
    for (i = 0; i < N; i++) {
        adj[i] = (double*)calloc(N, sizeof(double));
        inverse[i] = (double*)calloc(N, sizeof(double));
    }

    printf("\n----------------------------------------\n");
    printf("Matrisin ilk hali:\n");
    printMatrix(mat, N);
    printf("----------------------------------------\n");

    det = determinant(mat, N);

    if( det == 0){
        printf("Determinant 0 oldugu icin matrisin tersi yoktur!\n");
        return;
    }

    adjoint(mat, adj, N);

    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            inverse[i][j] = adj[i][j] / det;
        }
    }

    printf("\n----------------------------------------\n");
    printf("Matrisin tersi:\n");
    printMatrix(inverse, N);
    printf("----------------------------------------\n");

    for (i = 0; i < N; i++) {
        free(mat[i]);
        free(adj[i]);
        free(inverse[i]);
    }
    free(mat);
    free(adj);
    free(inverse);

}

void cholesky(){
    int N, i, j, k;
    int* ptr = &N;
    double** mat = NULL;
    double sum;

    take_mat(&mat, ptr);

    double* mat_C =(double*)calloc(N , sizeof(double));
    if(mat_C == NULL){
        printf("Yer ayirma basarisiz!");
        return;
    }

    printf("Cozum matrisini giriniz:\n");
    for(i = 0; i < N; i++){
        scanf("%lf", &mat_C[i]);
    }

    double* X =(double*)calloc(N , sizeof(double));
    if(X == NULL){
        printf("Yer ayirma basarisiz!");
        return;
    }

    double* Y =(double*)calloc(N , sizeof(double));
    if(Y == NULL){
        printf("Yer ayirma basarisiz!");
        return;
    }

    double** mat_U =(double**)calloc(N , sizeof(double*));
    if(mat_U == NULL){
        printf("Upper matris icin yer ayirma basarisiz!");
        return;
    }

    double** mat_L =(double**)calloc(N , sizeof(double*));
    if(mat_L == NULL){
        printf("Lower matris icin yer ayirma basarisiz!");
        return;
    }

    for(i = 0; i < N; i++){
        mat_L[i] = (double*)calloc(N, sizeof(double));
        mat_U[i] = (double*)calloc(N, sizeof(double));
        if(mat_L[i] == NULL || mat_U[i] == NULL){
            printf("Yer ayirma basarisiz!");
            return;
        }
    }

    for (j = 0; j < N; j++) {
        mat_U[j][j] = 1.0;
    }

    for (j = 0; j < N; j++) {
        for (i = j; i < N; i++) {
            sum = 0.0;
            for (k = 0; k < j; k++)
                sum += mat_L[i][k] * mat_U[k][j];
            mat_L[i][j] = mat[i][j] - sum;
        }
        for (i = j + 1; i < N; i++) {
            sum = 0.0;
            for (k = 0; k < j; k++)
                sum += mat_L[j][k] * mat_U[k][i];
            if (mat_L[j][j] == 0) {
                printf("Kosegende 0 olmamali!\n");
                return;
            }
            mat_U[j][i] = (mat[j][i] - sum) / mat_L[j][j];
        }
    }

    printf("----------------------------------------\n");
    printf("Lower matris (L):\n");
    printMatrix(mat_L, N);
    printf("----------------------------------------\n");
    printf("Upper matris (U):\n");
    printMatrix(mat_U, N);
    printf("----------------------------------------\n");


    for(i = 0; i < N; i++){
        sum = 0.0;
        for(j = 0; j < N; j++){
            sum += mat_L[i][j] * Y[j];
        }
        sum -= mat_L[i][i] * Y[i];
        Y[i] = (mat_C[i] - sum) / mat_L[i][i];
    }

    for(i = N - 1; i >= 0; i--){
        sum = 0.0;
        for(j = 0; j < N; j++){
            sum += mat_U[i][j] * X[j];
        }
        sum -= mat_U[i][i] * X[i];
        X[i] = (Y[i] - sum) / mat_U[i][i];
    }

    printf("\n----------------------------------------\n");
    printf("Degisken degerleri:\n");
    for(i = 0; i < N; i++){
        printf("x%d: %.4lf\n", i, X[i]);
    }
    printf("----------------------------------------\n");

    for (i = 0; i < N; i++) {
        free(mat[i]);
        free(mat_L[i]);
        free(mat_U[i]);
    }
    free(mat);
    free(mat_L);
    free(mat_U);
    free(X);
    free(Y);

}

void gauss_seidal(){
    int N, i, j, a, max, flag = 0, max_row;
    double epsilon, max_diff, temp, top, diff;

    printf("Kac denklem olacak:\n");
    scanf("%d", &N);

    double x[N], x_old[N];

    double** mat =(double**)calloc(N , sizeof(double*));
    if(mat == NULL){
        printf("Yer ayirma basarisiz!");
        return;
    }

    for(i = 0; i < N; i++){
        mat[i] = (double*)calloc(N + 1, sizeof(double));
        if(mat[i] == NULL){
            printf("Yer ayirma basarisiz!");
            return;
        }
    }

    printf("Denklemleri matris olarak giriniz (Son sutunlara sonuc degerleri girilmeli!):\n");
    for(i = 0; i < N; i++){
        for(j = 0; j < N + 1; j++){
            printf("[%d][%d]: ", i, j);
            scanf("%lf", &mat[i][j]);
        }
    }

    printf("Degiskenlerin baslangic degerlerini giriniz:\n");
    for(i = 0; i < N; i++){
        printf("x[%d]: ", i);
        scanf("%lf", &x[i]);
    }

    printf("Hata Degeri (Epsilon): ");
    scanf("%lf", &epsilon);

    printf("Max Iterasyon: ");
    scanf("%d", &max);

    for(i = 0; i < N; i++){
        max_row = i;
        for(a = i + 1; a < N; a++){
            if (fabs(mat[a][i]) > fabs(mat[max_row][i])) {
                max_row = a;
            }
        }

        if(max_row != i){
            for (j = 0; j < N + 1; j++) {
                temp = mat[i][j];
                mat[i][j] = mat[max_row][j];
                mat[max_row][j] = temp;
            }
        }
    }

    for (a = 0; a < max && !flag; a++) {
        max_diff = 0.0;
        for(i = 0; i < N; i++){
            x_old[i] = x[i];
        }

        for (i = 0; i < N; i++) {
            top = 0.0;
            for (j = 0; j < N; j++) {
                if (j != i) {
                    top += mat[i][j] * x[j];
                }
            }
            x[i] = (mat[i][N] - top) / mat[i][i];
            diff = fabs(x[i] - x_old[i]);
            if (diff > max_diff) {
                max_diff = diff;
            }
        }

        printf("\n----------------------------------------\n");
        printf("Iterasyon %d:\n", a + 1);
        for (i = 0; i < N; i++) {
            printf("x[%d] = %.4lf\n", i, x[i]);
        }
        printf("----------------------------------------\n");

        if(max_diff <= epsilon){
            flag = 1;
        }
    }

    printf("\n----------------------------------------\n");
    printf("Degiskenlerin Degerleri:\n");
    for(i = 0; i < N; i++){
        printf("x[%d] = %.4lf\n", i, x[i]);
    }
    printf("----------------------------------------\n");

    for (i = 0; i < N; i++) {
        free(mat[i]);
    }
    free(mat);

}

void num_diff(){
    char func[MAX];
    TokenQueue postfix;
    Token* tokens;
    take_func(func, &postfix, &tokens);
    
    double h, x;
    printf("h: "); scanf("%lf", &h);
    printf("x: "); scanf("%lf", &x);

    float ileri, geri, merkezi;

    ileri = (evaluatePostfix(&postfix, x + h) - evaluatePostfix(&postfix, x)) / h;
    geri = (evaluatePostfix(&postfix, x) - evaluatePostfix(&postfix, x - h)) / h;
    merkezi = (evaluatePostfix(&postfix, x+h) - evaluatePostfix(&postfix, x-h))/(2*h);

    printf("\n----------------------------------------\n");
    printf("Ileri Fark: %.4lf\n", ileri);
    printf("Geri Fark: %.4lf\n", geri);
    printf("Merkezi Fark: %.4lf\n", merkezi);
    printf("----------------------------------------\n");

    free(tokens);

}

void simpsons(){
    char func[MAX];
    TokenQueue postfix;
    Token* tokens;
    take_func(func, &postfix, &tokens);

    double x1, x2, xnew, h, S1, S2;
    int n, i;

    printf("x1:\n");
    scanf("%lf", &x1);
    printf("x2:\n");
    scanf("%lf", &x2);
    do{
        printf("n (hem 1/3 hem 3/8 icin 6nin kati olmali):\n");
        scanf("%d", &n);
    }while(n % 6 != 0);

    h = (x2 - x1) / n;

    S1 = evaluatePostfix(&postfix, x1) + evaluatePostfix(&postfix, x2);

    for(i = 1; i < n; i++){
        xnew = x1 + h*i;
        if(i % 2 != 0){
            S1 += 4*evaluatePostfix(&postfix, xnew);
        }else if(i % 2 == 0){
            S1 += 2*evaluatePostfix(&postfix, xnew);
        }
    }

    S1 = (S1 * h) / 3;

    printf("Simpson 1/3 ile alan: %.4lf\n", S1);
    printf("-------------------------------------\n");


    S2 = 0;

    S2 = evaluatePostfix(&postfix, x1) + evaluatePostfix(&postfix, x2);
    for(i = 1; i < n ; i ++){
        xnew = x1 + i * h;
        if(i % 3 == 0){
            S2 += 2 * evaluatePostfix(&postfix, xnew);
        }else{
            S2 += 3* evaluatePostfix(&postfix, xnew);
        }
    }
    S2 = S2 * 3 * h / 8; 

    printf("Simpson 3/8 ile alan: %.4lf\n", S2);
    printf("-------------------------------------\n");

    free(tokens);
}

void trapezoidal(){
    char func[MAX];
    TokenQueue postfix;
    Token* tokens;
    take_func(func, &postfix, &tokens);

    double x1, x2, h, S;
    int n, i;

    printf("x1:\n");
    scanf("%lf", &x1);
    printf("x2:\n");
    scanf("%lf", &x2);
    printf("n:\n");
    scanf("%d", &n);

    h = fabs(x2 - x1) / n;

    S = (evaluatePostfix(&postfix, x1) + evaluatePostfix(&postfix, x2)) / 2;

    for(i = 1; i < n ; i++){
        S += evaluatePostfix(&postfix, x1 + h*i);
    }

    S = S * h;

    printf("\n-------------------------------------\n");
    printf("Trapez yontemi ile alan: %.4lf\n", S);
    printf("-------------------------------------\n");

    free(tokens);
}

void gregory_newton(){
    int N, i, j;
    double h, x1, x2, x0, sonuc, temp = 1.0, p, fact = 1.0;
    printf("x1 ve x2:\n");
    scanf("%lf %lf", &x1, &x2);

    printf("h: ");
    scanf("%lf", &h);

    printf("Bulmak istediginiz deger: ");
    scanf("%lf", &x0);

    N = (x2 - x1) / h;

    double df[N + 1][N + 1];

    for (i = 0; i < N + 1; i++) {
        for (j = 0; j < N + 1; j++) {
            df[i][j] = 0.0;
        }
    }

    for(i = 0; i < N + 1; i++){
        printf("f(%.4lf): ", x1 + (h * i));
        scanf("%lf", &df[i][0]);
    }

    for(j = 1; j < N + 1; j++){
        for(i = 0; i < N + 1 - j; i++){
            df[i][j] = df[i + 1][j - 1] - df[i][j - 1];
        }
    }      

    sonuc = df[0][0];
    p = (x0 - x1) / h;
    for(i = 1; i < N; i++){
        temp *= (p - (i - 1));
        for(j = 1; j <= i; j++){
            fact *= j;
        }
        sonuc += (temp / fact) * df[0][i];
    }

    printf("\n----------------------------------------\n");
    printf("Sonuc: f(%.4lf): %.4lf\n", x0, sonuc);
    printf("-------------------------------------\n");
}

void main_menu(){

    printf("\n\n\nGiris menusune hos geldiniz!\n");
    printf("\n----------------------------------------\n");
    printf("Ornek fonksiyon girisi:\n 2*x^3+5*(2^(1*x^1))^1-1*(log_2(1*x^3))^1+3*tan(1*x^1)^2+1*arcsin(1*x^1)^1\n");
    printf("----------------------------------------\n");
    printf("\nQuit: 0\nBisection: 1\nRegula-Falsi: 2\nNewton-Raphson: 3\nInverse Matrix: 4\nCholesky (ALU): 5\nGauss-Seidal: 6\nNumerical Differentiation: 7\nSimpson's Rule: 8\nTrapezoidal Rule: 9\nGregory-Newton: 10\n");   
}

void take_mat(double*** mat, int* ptr){
    int i, j;

    do{
        printf("N: ");
        scanf("%d", ptr);
    }while(*ptr > MAX);

    *mat =(double**)calloc(*ptr , sizeof(double*));
    if(*mat == NULL){
        printf("Yer ayirma basarisiz!");
        return;
    }

    for(i = 0; i < *ptr; i++){
        *(*mat + i) = (double*)calloc(*ptr , sizeof(double));
        if(*(*mat + i) == NULL){
            printf("Yer ayirma basarisiz!");
            return;
        }
    }

    printf("Matris degerlerini giriniz:\n");
    for(i = 0; i < *ptr; i++){
        for(j = 0; j < *ptr; j++){
            printf("[%d][%d]: ", i, j);
            scanf("%lf", *(*mat + i) + j);
        }
    }

    printf("Matrix:\n");
    for(i = 0; i < *ptr; i++){
        for(j = 0; j < *ptr; j++){
            printf("%.4lf\t", *(*(*mat + i) + j));
        }
        printf("\n");
    }
}

void matcofactor(double** mat, double** temp, int p, int q, int N){
    int i = 0, j = 0, row, col;

    for(row = 0; row < N; row++){
        for(col = 0; col < N; col++){
            if(row != p && col != q){
                temp[i][j++] = mat[row][col];

                if(j == N - 1){
                    j = 0;
                    i++;
                }
            }
        }
    }
}

double determinant( double** mat, int N){
    double det = 0; 
    int sign = 1, i;
    double** temp = (double**)calloc(N, sizeof(double*));
    for (i = 0; i < N; i++) {
        temp[i] = (double*)calloc(N, sizeof(double));
    }

    if (N == 1) return mat[0][0];

    for(i = 0; i < N; i++){
        matcofactor(mat, temp, 0, i, N);
        det += sign* mat[0][i] * determinant(temp, N - 1);
        sign = -sign;
    }

    for (i = 0; i < N; i++) {
        free(temp[i]);
    }
    free(temp);

    return det;
}

void adjoint(double** mat, double** adjoint, int N){
    int i, j, sign = 1;
    double** temp = (double**)calloc(N, sizeof(double*));
    for (i = 0; i < N; i++) {
        temp[i] = (double*)calloc(N, sizeof(double));
    }

    if ( N == 1){
        adjoint[0][0] = 1;
        return;
    }

    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            matcofactor(mat, temp, i, j, N);

            sign = ((i + j) % 2 == 0) ? 1 : -1;

            adjoint[j][i] = sign * determinant(temp, N - 1);
        }
    }

    for (i = 0; i < N; i++) {
        free(temp[i]);
    }
    free(temp);

}

void printMatrix(double** mat, int N){
    int i, j;
    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            printf("%.4lf\t", mat[i][j]);
        }
        printf("\n");
    }
}

Token* tokenize(const char* input, int* token_count){
    Token* tokens = (Token*) malloc(MAX * sizeof(Token));
    char num_buf[MAX_TOKEN_LEN];
    char func_buf[MAX_TOKEN_LEN];
    int i = 0, t = 0, j;

    while(input[i] != '\0'){

        if(input[i] == ' '){ 
            i++;
        }
        else if(input[i] == '-' && (i == 0 || strchr("+-*/^(", input[i - 1]) != NULL)){
            if((input[i + 1] >= '0' && input[i + 1] <= '9') || input[i + 1] == '.'){
                j = 0;
                num_buf[j++] = input[i++];
                while(((input[i] >= '0' && input[i] <= '9') || input[i] == '.') && j < MAX_TOKEN_LEN - 1){
                    num_buf[j++] = input[i++];
                }
                num_buf[j++] = '\0';
                tokens[t].type = TOKEN_NUMBER;
                strcpy(tokens[t].str, num_buf);
                t++;
            }else{
                tokens[t].type = TOKEN_FUNCTION;
                strcpy(tokens[t].str, "neg");
                t++;
                i++;
            }
        }
        else if((input[i] >= '0' && input[i] <= '9') || (input[i] == '.')){
            
            j = 0;

            while (((input[i] >= '0' && input[i] <= '9') || input[i] == '.') && j < MAX_TOKEN_LEN - 1) {
                num_buf[j++] = input[i++];
            }
            num_buf[j++] = '\0';

            tokens[t].type = TOKEN_NUMBER;
            strcpy(tokens[t].str, num_buf);
            t++;
        }
        else if(strchr("+-*/^()", input[i]) != NULL){
            tokens[t].type = (input[i] == '(') ? TOKEN_LPAREN : (input[i] == ')') ? TOKEN_RPAREN : TOKEN_OPERATOR;
            tokens[t].str[0] = input[i];
            tokens[t].str[1] = '\0';
            i++;
            t++;
        }
        else if ((input[i] >= 'a' && input[i] <= 'z') || (input[i] >= 'A' && input[i] <= 'Z')) {
            int j = 0;
            while (((input[i] >= 'a' && input[i] <= 'z') || (input[i] >= 'A' && input[i] <= 'Z') || (input[i] >= '0' && input[i] <= '9') || input[i] == '_') && j < MAX_TOKEN_LEN - 1) {
                func_buf[j++] = input[i++];
            }
            func_buf[j] = '\0';
            if (strcmp(func_buf, "sin") == 0 || strcmp(func_buf, "cos") == 0 ||
                strcmp(func_buf, "tan") == 0 || strcmp(func_buf, "arcsin") == 0 || 
                strcmp(func_buf, "arccos") == 0 || strcmp(func_buf, "arctan") == 0 || 
                strncmp(func_buf, "log_", 4) == 0 || strcmp(func_buf, "exp") == 0
                ){
                tokens[t].type = TOKEN_FUNCTION;
                strcpy(tokens[t].str, func_buf);
                t++;
            } else if (strcmp(func_buf, "x") == 0) {
                tokens[t].type = TOKEN_VARIABLE;
                strcpy(tokens[t].str, func_buf);
                t++;
            } else if(strcmp(func_buf, "e") == 0){
                tokens[t].type = TOKEN_NUMBER;
                strcpy(tokens[t].str, "2.71828182");
                t++;
            } else {
                printf("Bilinmeyen degisken: %s\n", func_buf);
            }
        }     
    }
    *token_count = t;
    return tokens;
}

void initStack(TokenStack *stack) {
    stack->top = -1;
}

int isEmptyStack(TokenStack *stack) {
    return stack->top == -1;
}

void pushStack(TokenStack *stack, Token tok) {
    stack->data[++stack->top] = tok;
}

Token popStack(TokenStack *stack) {
    Token dummy;
    dummy.type = TOKEN_NUMBER;
    dummy.str[0] = 0;
    return isEmptyStack(stack) ? dummy : stack->data[stack->top--];
}

Token peekStack(TokenStack *stack) {
    Token dummy = { .type = TOKEN_NUMBER, .str = 0 };
    return isEmptyStack(stack) ? dummy : stack->data[stack->top];
}

void initQueue(TokenQueue *queue) {
    queue->size = 0;
}

void enqueue(TokenQueue *queue, Token tok) {
    queue->data[queue->size++] = tok;
}

void initDoubleStack(DoubleStack *stack) {
    stack->top = -1;
}

void pushDoubleStack(DoubleStack *stack, double val) {
    stack->data[++stack->top] = val;
}

double popDoubleStack(DoubleStack *stack) {
    return stack->data[stack->top--];
}

int precedence(const char *op) {
    if (strcmp(op, "^") == 0) return 4;
    if (strcmp(op, "*") == 0 || strcmp(op, "/") == 0) return 3;
    if (strcmp(op, "+") == 0 || strcmp(op, "-") == 0) return 2;
    return 0;
}


int isLeftAssociative(const char *op) {
    return strcmp(op, "^") != 0;
}

void shuntingYard(Token *inputTokens, int inputSize, TokenQueue *output) {
    TokenStack operatorStack;
    initStack(&operatorStack);
    initQueue(output);
    int flag, i;

    for (i = 0; i < inputSize; ++i) {
        Token tok = inputTokens[i];

        if (tok.type == TOKEN_NUMBER || tok.type == TOKEN_VARIABLE) {
            enqueue(output, tok);
        } else if (tok.type == TOKEN_FUNCTION) {
            pushStack(&operatorStack, tok);
        } else if (tok.type == TOKEN_OPERATOR) {
            flag = 0;
            while (!isEmptyStack(&operatorStack) && !flag) {
                Token top = peekStack(&operatorStack);
                if ((top.type == TOKEN_FUNCTION) ||
                    (top.type == TOKEN_OPERATOR &&
                     (precedence(top.str) > precedence(tok.str) ||
                      (precedence(top.str) == precedence(tok.str) &&
                       isLeftAssociative(tok.str))))) {
                    enqueue(output, popStack(&operatorStack));
                } else {
                    flag = 1;
                }
            }
                pushStack(&operatorStack, tok);
        } else if (tok.type == TOKEN_LPAREN) {
            pushStack(&operatorStack, tok);
        } else if (tok.type == TOKEN_RPAREN) {
            while (!isEmptyStack(&operatorStack) && peekStack(&operatorStack).type != TOKEN_LPAREN) {
                enqueue(output, popStack(&operatorStack));
            }
            if (!isEmptyStack(&operatorStack) && peekStack(&operatorStack).type == TOKEN_LPAREN) {
                popStack(&operatorStack); 
            }
            if (!isEmptyStack(&operatorStack) && peekStack(&operatorStack).type == TOKEN_FUNCTION) {
                enqueue(output, popStack(&operatorStack));
            }
        }
    }

    while (!isEmptyStack(&operatorStack)) {
        enqueue(output, popStack(&operatorStack));
    }
}

double evaluatePostfix(TokenQueue *postfix, double x_value) {
    DoubleStack stack;
    initDoubleStack(&stack);
    double num, a, b, result;
    int base, i;

    for (i = 0; i < postfix->size; ++i) {
        Token tok = postfix->data[i];

        if (tok.type == TOKEN_NUMBER) {
            num = atof(tok.str);
            pushDoubleStack(&stack, num);
        } else if (tok.type == TOKEN_VARIABLE) {
            pushDoubleStack(&stack, x_value);
        } else if (tok.type == TOKEN_OPERATOR) {
            if (stack.top < 1) {
                printf("Error: Stack underflow.\n");
                return 0;
            }
            b = popDoubleStack(&stack);
            a = popDoubleStack(&stack);
            result = 0;

            if (strcmp(tok.str, "+") == 0) result = a + b;
            else if (strcmp(tok.str, "-") == 0) result = a - b;
            else if (strcmp(tok.str, "*") == 0) result = a * b;
            else if (strcmp(tok.str, "/") == 0){
                if (b == 0) {
                    printf("Error: Sifir paydada olamaz.\n");
                    return 0;
                }
                result = a / b;
            }
            else if (strcmp(tok.str, "^") == 0) result = pow(a, b);

            pushDoubleStack(&stack, result);
        } else if (tok.type == TOKEN_FUNCTION) {
            a = popDoubleStack(&stack);
            result = 0;

            if (strcmp(tok.str, "sin") == 0) result = sin(a);
            else if (strcmp(tok.str, "cos") == 0) result = cos(a);
            else if (strcmp(tok.str, "tan") == 0) result = tan(a);
            else if (strcmp(tok.str, "arcsin") == 0) result = asin(a);
            else if (strcmp(tok.str, "arccos") == 0) result = acos(a);
            else if (strcmp(tok.str, "arctan") == 0) result = atan(a);
            else if(strcmp(tok.str, "neg") == 0) result = -a;
            else if (strncmp(tok.str, "log_", 4) == 0){
                base = atoi(tok.str + 4);
                if (a <= 0) {
                    printf("Log ici negatif ya da sifir olamaz: log_%d(%.4lf)\n", base, a);
                    return 0;
                }
                if(base <= 1){
                    printf("Gecersiz taban degeri: %s\n", tok.str);
                    return 0;
                }
                result = log(a) / log(base);
            }
            else if (strcmp(tok.str, "exp") == 0) result = exp(a);
            else{
                printf("Bilinmeyen Fonksiyon: %s\n", tok.str);
                return 0;
            }

            pushDoubleStack(&stack, result);
        }
    }

    double final_result = popDoubleStack(&stack);
    return final_result;
}