call make clean -f Makefile TARGET=1 DEBUG=0
call make -f Makefile TARGET=1 DEBUG=0
call make clean -f Makefile TARGET=1 DEBUG=1
call make -f Makefile TARGET=1 DEBUG=1

rem xcopy /y ..\..\..\BuildFiles\EcoOS\arm64-v8a\StaticRelease\libABEAF60061DB4BD99069992F52B8C41D.a %ECO_FRAMEWORK%\Eco.Uart1Lab\BuildFiles\EcoOS\arm64-v8a\StaticRelease\
rem xcopy /y ..\..\..\BuildFiles\EcoOS\arm64-v8a\DynamicRelease\ABEAF60061DB4BD99069992F52B8C41D.so %ECO_FRAMEWORK%\Eco.Uart1Lab\BuildFiles\EcoOS\arm64-v8a\DynamicRelease\
