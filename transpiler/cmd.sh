alias antlr4='java -jar /home/samshia/Documents/TESI/ANTLR4/es1/thirdparty/antlr/antlr-4.13.2-complete.jar'
antlr4 antlr-4.x-complete.jar -Dlanguage=Cpp -o ./generated AslGrammar.g4
g++ -std=c++17 *.cpp -o compiler   -I /usr/local/include/antlr4-runtime   \
    -lantlr4-runtime   -lpthread


    