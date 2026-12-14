#include "unity.h"
#include "devices.h"
#include <errno.h> //-EINVAL = CONSTANTE ERRADA

void testCarInvalidGreen(void){

    int resultado; 
    int valorG = 2;
    int valorY = 0;
    int valorR = 0;

    resultado = set_carLeds(valorG,valorY,valorR);


    TEST_ASSERT_EQUAL_INT(-EINVAL,resultado);
    

}

void testCarInvalidYellow(void){

    int resultado; 
    int valorG = 0;
    int valorY = 2;
    int valorR = 0;

    resultado = set_carLeds(valorG,valorY,valorR);


    TEST_ASSERT_EQUAL_INT(-EINVAL,resultado);
    

}

void testCarInvalidRed(void){

    int resultado; 
    int valorG = 0;
    int valorY = 0;
    int valorR = 2;

    resultado = set_carLeds(valorG,valorY,valorR);


    TEST_ASSERT_EQUAL_INT(-EINVAL,resultado);
    

}

void testCarRed(void){

    int resultado; 
    int valorG = 0;
    int valorY = 0;
    int valorR = 1;

    resultado = set_carLeds(valorG,valorY,valorR);


    TEST_ASSERT_EQUAL_INT(0,resultado);
    

}

void testCarYellow(void){

    int resultado; 
    int valorG = 0;
    int valorY = 1;
    int valorR = 0;

    resultado = set_carLeds(valorG,valorY,valorR);


    TEST_ASSERT_EQUAL_INT(0,resultado);
    

}

void testCarGreen(void){

    int resultado; 
    int valorG = 1;
    int valorY = 0;
    int valorR = 0;

    resultado = set_carLeds(valorG,valorY,valorR);


    TEST_ASSERT_EQUAL_INT(0,resultado);
    

}

void testInvalidPedestrianRed(void){
    int resultado;
    int ValorG = 0;
    int ValorR=2;

    resultado = set_pedestrianLeds(ValorG,ValorR);
    TEST_ASSERT_EQUAL_INT(-EINVAL,resultado);

}


void testInvalidPedestrianGreen(void){
    int resultado;
    int ValorG = 2;
    int ValorR = 0;

    resultado = set_pedestrianLeds(ValorG,ValorR);
    TEST_ASSERT_EQUAL_INT(-EINVAL,resultado);

}




void testPedestrianGreen(void){
    int resultado;
    int ValorG = 1;
    int ValorR = 0;

    resultado = set_pedestrianLeds(ValorG,ValorR);
    TEST_ASSERT_EQUAL_INT(0,resultado);

}

void testPedestrianRed(void){
    int resultado;
    int ValorG = 0;
    int ValorR = 1;

    resultado = set_pedestrianLeds(ValorG,ValorR);
    TEST_ASSERT_EQUAL_INT(0,resultado);

}

void testSetupLeds(void){

    int resultado;
    resultado = setup_leds();
    TEST_ASSERT_EQUAL_INT(0,resultado);

}

void setUp(void){

    int resultado;
    resultado = setup_leds();
    TEST_ASSERT_EQUAL_INT(0,resultado);

}

void tearDown(void){

    int resultadoC;
    int resultadoP;
    int ValorG = 0;
    int ValorR = 0;
    int ValorY = 0;
    

    resultadoC=set_carLeds(ValorG,ValorY,ValorR);
    resultadoP=set_pedestrianLeds(ValorG,ValorR);

    TEST_ASSERT_EQUAL_INT(0,resultadoC);
    TEST_ASSERT_EQUAL_INT(0,resultadoP);


}



	int main(void){

    UNITY_BEGIN();

    RUN_TEST(testCarInvalidGreen);
    RUN_TEST(testCarInvalidYellow);
    RUN_TEST(testCarInvalidRed);

    RUN_TEST(testCarRed);
    RUN_TEST(testCarYellow);
    RUN_TEST(testCarGreen);

    RUN_TEST(testInvalidPedestrianRed);
    RUN_TEST(testInvalidPedestrianGreen);

    RUN_TEST(testPedestrianGreen);
    RUN_TEST(testPedestrianRed);

    RUN_TEST(testSetupLeds);

    return UNITY_END();
}
