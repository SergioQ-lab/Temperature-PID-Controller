[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/ILHZUifj)
# temperature-control-embedded
por Sergio Quesada Moreno
## Manual del proyecto final CPC

Leer antes de usar mi programa
La referencia está en 0 y mis parámetros PID están puestos cuando ejecutas el programa la primera vez.
Hay que introducir el puerto y pulsar el botón antes de poder hacer nada.
Si solo escribes el parámetro no se actualiza, hay que pulsar enter para actualizar los parámetros de los campos de texto.
## Setup en windows
1. Conectar la tarjeta al ordenador
2. Buscar en el explorador de windows -> administrador de dispositivos -> puertos (COMx)  
[![Screenshot-from-2026-01-08-00-03-04.png](https://i.postimg.cc/hjLpT9vR/Screenshot-from-2026-01-08-00-03-04.png)](https://postimg.cc/VrNqc0XK)
3. Abrir vscode y poner los 2 repositorios en la misma carpeta para crear un workspace.
4. Para inyectar el código al stm pulsar upload de platformio.
5. Para ejecutar el desktop en windows pulsar ctrl+shift+B.
6. Introducir el puerto en el campo de puerto y pulsar “conectar”.
## Setup en linux
1. Enchufar la tarjeta al ordenador
2. Escribir en terminal “lsusb” y ver que detecta la tarjeta
[![Screenshot-from-2026-01-07-21-54-07.png](https://i.postimg.cc/90Xt9Ksk/Screenshot-from-2026-01-07-21-54-07.png)](https://postimg.cc/JDgkV6r3)
3. Escribir en terminal ls “/dev/tty” y autocompleta para ver el puerto ttyUSB o ttyACM
4. Abrir vscode para inyectar el código al stm pulsar upload de platformio.
5. Abrir una terminal en vscode donde está el desktop y escribir en bash:
6. g++ src/main.cpp -o build/main $(fltk-config --ldflags) && ./build/main
   Introducir el puerto en el campo de puerto y pulsar “conectar”.
## Explicación de la interfaz gráfica
[![Screenshot-from-2026-01-07-18-37-57.png](https://i.postimg.cc/VLRp3cYM/Screenshot-from-2026-01-07-18-37-57.png)](https://postimg.cc/qzN13S6M)
1. **Selector de Puerto serie**  
   Por predeterminado está en COM3 o /dev/ttyACM0 en linux, cámbialo al que se haya conectado tu tarjeta.
3. **Botón de conexión con la tarjeta**  
El programa se iniciará cuando pulses el botón, de esta forma no se intentará conectar al puerto predeterminado sin la intervención del usuario.
4. **Gráfica de temperatura respecto al tiempo**
En esta gráfica se representa la referencia y la temperatura de la NTC.
Está limitada de 0 a 100 grados centígrados y representa puntos por 5 minutos antes de empezar a hacer scroll. De esta forma es más sencillo calcular el PID gráficamente.
5. **Lectura de Temperatura de la NTC**  
La referencia impuesta por el usuario de color rojo.
La temperatura de la NTC en color verde.
6. **Modo lazo abierto (Señal escalón)**  
Con ese campo de entrada puedes enviar un valor de PWM determinado, se desactiva el lazo y se puede observar la respuesta del sistema sin realimentar.
El valor pwm no se refresca hasta que no se pulse la tecla enter.
Para volver al modo lazo cerrado solo hay que mover el slider de temperatura.
7. **Telemetría recibida de la tarjeta**  
Aquí se muestran los datos recibidos por la tarjeta: Temperatura de referencia, Temperatura de la NTC, Error y valor PWM actual.
8. **Slider selector de temperatura de referencia**  
Este slider te permite seleccionar la temperatura a la que quieres que se mantenga la NTC de la planta.
9. **Campos para configurar los parámetros del PID**  
Los valores proporcional, integrativo y derivativo no se envían hasta que no se pulse la tecla enter.


## Datos obtenidos de probar la señal escalón:
### Valores medidos
Valor PWM = 255  
Temperatura de inicio = 21 ℃  
Temperatura final = 69 ℃  
T=69-21=48 ℃  
En la recta más inclinada 0.66 ℃/s  
Llegó al 63% del valor final en 70 segundos.  
### Calculado a partir de las mediciones
K= 48/255 = 0.188  
L = 7.2 s  
T = 70 s  

### Según Zieger-Nichols
[![Screenshot-from-2026-01-03-19-07-08.png](https://i.postimg.cc/B6PtVgD7/Screenshot-from-2026-01-03-19-07-08.png)](https://postimg.cc/7GDxCSKS)  
$$K_i = \frac{Kp}{2 \cdot L}$$  
$$Kd = 0,5 \cdot Kp \cdot L$$  
### PID muy rápido
He calculado que para un controlador PID muy rápido  
$$K_p = \frac{1.2 \cdot 70}{8 \cdot 0.188} = 62.05$$  
$$K_i = \frac{55}{2L} = 3.87$$   
$$K_d = 0.5 \cdot L \cdot 55 = 198$$  
### PID más estable
Zieger-Nichols es muy rápido, el sistema tiene inercia térmica y produce muchas sobreoscilaciones, he suavizado los parámetros para que la respuesta sea todo lo rápido que se pueda pero que no se pase de la referencia.
también son los parámetros que dejaré por predeterminado:  
$$K_p = 35.0$$  
$$K_i = 1.5$$  
$$K_d = 25$$  

## Posibles errores
- Comprobar que fltk y gcc están descargados en ambos casos si no funciona  
  fltk-config –version -> 1.4.4  
  gcc –version -> 15.2.1  
- La terminal tiene que ser de Bash.  
  Si da algún error de permisos escribir en una terminal:  
  sudo chmod 777 /dev/bus/usb/003/004  
[![Screenshot-from-2026-01-07-21-54-07.png](https://i.postimg.cc/90Xt9Ksk/Screenshot-from-2026-01-07-21-54-07.png)](https://postimg.cc/JDgkV6r3)  
en mi caso es bus 003 y device 004
