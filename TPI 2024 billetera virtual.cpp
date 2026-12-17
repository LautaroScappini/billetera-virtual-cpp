#include <stdio.h>
#include<string.h>
#include<stdlib.h>
//--------- ESTRUCTURAS ---------//

//Estructura de CVU
struct cvu_str {
	int dv;
	int ncuenta;	//del digito 9 al 21 <-- incremento automatico
	char primerbloque[9];
};
 
 //Estructura de USUARIOS con la de CVU
struct usuarios_str {
	char cuil[50],nombre_completo[50],telefono[50],email[50],alias[15],contra[30];
	struct cvu_str cvu;
	int condicion_iva;	//000000310000212
	float saldo;
}usuarios;
 
//Estructura de CBU
struct cbu_str {
	int nentidad,nsucursal,dv1,dv2,ncuenta;	//nentidad=3 digitos(dato fijo) + nsucursal 4 digitos(dato fijo) + ncuenta=13(incrementa) + dv=2(dato fijo) 
};

//Estructura de CUENTA DE BANCOS con CBU
struct cuentabanco_str {
	int tipo;
	struct cbu_str cbu;
	char cuil[50];
}cuentabanco;
 
//Estructura de MOVIMIENTOS 
struct movimiento_str {
	int tipo, dia,mes,anio;
	float monto,IIBB;
	char cuil_emisor[50],cuil_receptor[50];
}movimientos; 
 
//--------- FUNCIONES ---------//

//Funciones para dar de alta al usuario
void registrar_usuario();
int permitir_registro(char cuilaux[]);
int controlar_alias(char aliasaux[]);
int existe_alias(char aliasaux[]);
int controlar_contra(char contraaux[]);
int existe_contra(char contraaux[]);
int control_email(char emailaux[]);
int controlar_celular(char telefonoaux[]);
int incrementocvu_usuario();

//Funciones para iniciar sesion
void acceso_cuenta();
void gestion_cuenta(char cuilaux[]);

	//Funciones para las operaciones
	void usuario_operaciones(char cuilaux[]);
	void ingresar_dinero(char cuilaux[]);
	float control_monto();
	void transferencia(char cuilaux[]);
	void transferencia_cbu_cvu(char cuilaux[]);
	void t_cbu(char cuilaux[]);
	void t_cvu(char cuilaux[]);
	void alias_usuario(char cuilaux[]);
	void pagar_servicios(char cuilaux[]);
	void pagos(char cuilaux[]);
	
	//Funciones para las consultas de usuario
	void consultas_usuarios(char cuilaux[]);
	void saldo_actual(char cuilaux[]);
	void movimiento_fecha(char cuilaux[]);
	void movimiento_tipo(char cuilaux[]);
	void movimiento_monto(char cuilaux[]);
	void transferencias_recibidas(char cuilaux[]);
	void transferencias_realizadas(char cuilaux[]);
	void pagos_realizados(char cuilaux[]);
	void retencion_iibb(char cuilaux[]);
	void movimiento_usuario(char cuilaux[]);
	
//Funciones consultas generales	
void consultas_generales();
void saldo_actual1();
void movimiento_fecha1();
void movimiento_tipo1();
void movimiento_monto1();
void transferencias_realizadas1();
void pagos_realizados1();
void retencion_iibb1();
void movimiento_usuario1();
void umbral_especifico();
	

//Funciones cuenta de banco
void cuenta_banco();
int incremento_ncuentacbu();

//--------- MENU PRINCIPAL ---------//
int main() {
	int controlbucle=0;
	char opcion[5];
	
	printf("--------------------------------------\n\tMENU PRINCIPAL\n--------------------------------------");
	while(controlbucle!=1) {
		printf("\n1) REGISTRARSE\n2) INICIAR SESION\n3) CONSULTAS GENERALES\n4) CUENTA DE BANCO\n0) SALIR\n");
		printf("\nElija una opcion: ");
		fgets(opcion,5,stdin);
		fflush(stdin);
		if (opcion[0]=='1' && opcion[1]=='\n') {
			registrar_usuario();
		}
		if (opcion[0]=='2' && opcion[1]=='\n') {
			acceso_cuenta();
		}
		if (opcion[0]=='3' && opcion[1]=='\n') {
			consultas_generales();
		}
		if (opcion[0]=='4' && opcion[1]=='\n') {
			cuenta_banco();
		}
		if (opcion[0]=='0' && opcion[1]=='\n') {
			controlbucle=1;
		}
		if ((opcion[0]!='1' && opcion[0]!='2' && opcion[0]!='3' && opcion[0]!='4' && opcion[0]!='0') || opcion[1]!='\n') {
			printf("\nOpcion incorrecta, intente nuevamente!\n");
		}
	}
  
return 0;
}

void registrar_usuario() {
	FILE *pusuario;
	int controlregistro=0,controlalias=0,controlcontra=0,ncuentaux=0,encontroemail=1,controlcelular=1,controlnombre=1,i;
	char cuilaux[50],aliasaux[15],contraaux[50],emailaux[50],telefonoaux[50],ivacadena[5];
	
	printf("\n----------------------\n\tREGISTRARSE\n----------------------\n");
	printf("\n- CUIL/CUIT: ");
	fgets(cuilaux,50,stdin);
    fflush(stdin);
	controlregistro=permitir_registro(cuilaux);
	
	if (controlregistro == 1){
		printf("\nEl usuario ya se encuentra registrado!\n");
		printf("\n---------- VOLVIO AL MENU PRINCIPAL ----------\n");
	}
	else { 
	    while(controlcontra==0){ 
			printf("\n- CONTRASENIA: ");
			fgets(contraaux,30,stdin);
			fflush(stdin);
			controlcontra=controlar_contra(contraaux);
		}
		while(controlalias==0){ 
			printf("\n- ALIAS: ");
			fgets(aliasaux,15,stdin);
			fflush(stdin);
			controlalias=controlar_alias(aliasaux);
		} 
		while(encontroemail==1) {
			printf("\n- E-MAIL: ");
			fgets(emailaux,50,stdin);
			fflush(stdin);
            encontroemail=control_email(emailaux);
		}		
		while(controlcelular==1) { 
			controlcelular=controlar_celular(telefonoaux);
		}
		
		pusuario=fopen("usuarios.dat","a+b");
		if(pusuario!=NULL) {
			ncuentaux=incrementocvu_usuario();
			ncuentaux++;
			usuarios.cvu.ncuenta=ncuentaux;
			usuarios.cvu.dv=2;
			strcpy(usuarios.cvu.primerbloque,"00000031");
			strcpy(usuarios.cuil,cuilaux);
			strcpy(usuarios.contra,contraaux);
			strcpy(usuarios.alias,aliasaux);
			strcpy(usuarios.email,emailaux);
		    strcpy(usuarios.telefono,telefonoaux);
		    
		    while(controlnombre==1) { 
			    i=0;
			    controlnombre=0; 
			    printf("\n- Nombre y Apellido: ");
			    fgets(usuarios.nombre_completo,50,stdin);
			    fflush(stdin);
			    while(i<=49 && usuarios.nombre_completo[i]!='\n' && controlnombre!=1) {
					if((usuarios.nombre_completo[i]>='a' && usuarios.nombre_completo[i]<='z') || (usuarios.nombre_completo[i]>='A' && usuarios.nombre_completo[i]<='Z') || usuarios.nombre_completo[i]==' ') { 
                    	controlnombre=0;
					}
					else {
						controlnombre=1;
					}
					if(controlnombre==1) {
						printf("\nNombre y apellido invalidos, intente nuevamente!\n");
					}
                    i++; 
			    }
			}
			usuarios.condicion_iva=0;
			while(usuarios.condicion_iva!=1 && usuarios.condicion_iva!=2 && usuarios.condicion_iva!=3 && usuarios.condicion_iva!=4 && usuarios.condicion_iva!=5 && usuarios.condicion_iva!=6 && usuarios.condicion_iva!=7 && usuarios.condicion_iva!=8) {
				printf("\n- CONDICION FRENTE AL IVA:\n");
				printf("\n1) IVA Sujeto Exento\n2) Responsable Inscripto\n3) Sujeto no categorizado\n4) Proveedor del Exterior\n5) Cliente del Exterior\n6) IVA Liberado - Ley N 19.640\n7) Monotributista\n8) IVA No Alcanzado\n");
				printf("\nElija una opcion: ");
				fgets(ivacadena,5,stdin);
				fflush(stdin);
				if(ivacadena[0]=='1' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=1;
				}
				if(ivacadena[0]=='2' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=2;
				}
				if(ivacadena[0]=='3' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=3;
				}
				if(ivacadena[0]=='4' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=4;
				}
				if(ivacadena[0]=='5' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=5;
				}
				if(ivacadena[0]=='6' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=6;
				}
				if(ivacadena[0]=='7' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=7;
				}
				if(ivacadena[0]=='8' && ivacadena[1]=='\n') {
					usuarios.condicion_iva=8;
				}
				if (usuarios.condicion_iva!=1 && usuarios.condicion_iva!=2 && usuarios.condicion_iva!=3 && usuarios.condicion_iva!=4 && usuarios.condicion_iva!=5 && usuarios.condicion_iva!=6 && usuarios.condicion_iva!=7 && usuarios.condicion_iva!=8) {
					printf("\nOpcion incorrecta, intente nuevamente!\n");
				}
			}
			usuarios.saldo=0;
			fwrite(&usuarios,sizeof(struct usuarios_str),1,pusuario);
			printf("\n---------- REGISTRO EXITOSO ----------\n");
			printf("\n---------- VOLVIO AL MENU PRINCIPAL ----------\n");
			fclose(pusuario);
		}else{
			printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
		}
	}	
}

int permitir_registro(char cuilaux[]) {		//controla si el cuil es unico o ya existe 
	FILE *pusuario;
    int controlregistro=0,i,bandera=1;
	
	while(bandera==1) {
		bandera=0;
		i=0;
		while(i<=49 && bandera!=1 && cuilaux[i]!='\n') {
			if(cuilaux[i]!='0' && cuilaux[i]!='1' && cuilaux[i]!='2' && cuilaux[i]!='3' && cuilaux[i]!='4' && cuilaux[i]!='5' && cuilaux[i]!='6' && cuilaux[i]!='7' && cuilaux[i]!='8' && cuilaux[i]!='9') {
				bandera=1;
			}
			i++;
		}
		if(i!=11) {
			bandera=1;
		}
		if(bandera==1) {
			printf("\nDato invalido!\n . Unicamente numeros, sin separacion entre los digitos.\n . 11 digitos\n");
			printf("\n- CUIL/CUIT: ");
	    	fgets(cuilaux,50,stdin);
	    	fflush(stdin);
		}
	}
	
    pusuario=fopen("usuarios.dat","a+b");
    pusuario=fopen("usuarios.dat","rb");
    
    if(pusuario!=NULL) {
		fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);  
        while(!feof(pusuario)) {
			if(strcmp(cuilaux,usuarios.cuil)==0) {
				controlregistro=1;
				fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
			}
            fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);  
		}
        fclose(pusuario);
	}
    else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
	
return(controlregistro);
}

int controlar_contra(char contraaux[]) {
	FILE *pusuario;
	int controlcontra=0,bandera=0,i=0;
	
	while(i<21 && contraaux[i]!='\n' && contraaux[i]!=' ') {
		i++;  
	}
	if(i<6 || i>21) {
		bandera=1;
		printf("\nDato invalido!\n . Entre 6 y 20 caracteres\n");
	}
	if(bandera==0) {
		controlcontra=existe_contra(contraaux);
	}
    
return(controlcontra);
}

int existe_contra(char contraaux[]) {
	FILE *pusuario;
	int controlcontra=1;
	
	pusuario=fopen("usuarios.dat","rb");
	
	if (pusuario!=NULL) {
		fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);  
        while(!feof(pusuario)) {
			if(strcmp(usuarios.contra,contraaux)==0) {
				controlcontra=0;
				printf("\nContrasenia existente, intente nuevamente\n");
			}
            fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
		} 
        fclose(pusuario);
	}
	else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
return(controlcontra);
}

int controlar_alias(char aliasaux[]) {
	FILE *pusuario;
	int controlalias=0,bandera=0,i=0;
	
	while(i<15 && aliasaux[i]!='\n' && aliasaux[i]!=' ') {
		i++;  
	}
	if(i<6 || i>12) {
		bandera=1;
		printf("\nDato invalido!\n . Entre 6 y 12 caracteres\n");
	}
	if(bandera==0) {
		controlalias=existe_alias(aliasaux);
	}
    
return(controlalias);
}

int existe_alias(char aliasaux[]) {
	FILE *pusuario;
	int controlalias=1;
	
	pusuario=fopen("usuarios.dat","rb");
	
	if (pusuario!=NULL) {
		fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);  
        while(!feof(pusuario)) {
			if(strcmp(usuarios.alias,aliasaux)==0) {
				controlalias=0;
				printf("\nAlias existente, intente nuevamente\n");
			}
            fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
		} 
        fclose(pusuario);
	}
	else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
return(controlalias);
}

int control_email(char emailaux[]) { //verifica si  el email ya se encuentra registrado//
	  FILE *pusuario;
	  int encontroemail=0,bandera=0;
	   
	   while(((strstr(emailaux,"@gmail.com"))==NULL) && bandera!=1){
	   	    bandera=1;
	   }
	   
	       while(bandera==1){
	       	    printf("dato invalido");
	       	    printf("\n- E-MAIL: ");
			    fgets(emailaux,50,stdin);
			    fflush(stdin);
			    if((strstr(emailaux,"@gmail.com"))!=NULL){
			    	bandera=0;
				}
		   }
		   
	   if (strlen(emailaux)>6) { 
	     pusuario=fopen("usuarios.dat","rb");
       if (pusuario!=NULL) { 
         fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
          while(!feof(pusuario)) { 
            if(strcmp(emailaux,usuarios.email)==0) { 
              encontroemail=1;
			}
            fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
		  }
         fclose(pusuario);
	   } 
	    else { 
	     printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	   } 
	  
	  if (encontroemail==1) { 
	    printf("\nEmail existente, intente nuevamente\n");
	  }
   }
    else { 
      printf("\nmas de 6 caracteres\n");
      encontroemail=1;
	}	   
	   
	  return encontroemail;
	} 

int controlar_celular(char telefonoaux[]) {
	FILE *pusuario;
	int controlcelular=1,i;
	  
	while(controlcelular==1) {
		controlcelular=0;
		i=0;
		printf("\n- Numero de celular: ");
        fgets(telefonoaux,50,stdin);
        fflush(stdin);
		while(i<=49 && telefonoaux[i]!='\n' && controlcelular!=1) {
			if(telefonoaux[i]!='0' && telefonoaux[i]!='1' && telefonoaux[i]!='2' && telefonoaux[i]!='3' && telefonoaux[i]!='4' && telefonoaux[i]!='5' && telefonoaux[i]!='6' && telefonoaux[i]!='7' && telefonoaux[i]!='8' && telefonoaux[i]!='9') {
            	controlcelular=1;
		 	}
			i++;
		}
		if(i!=10) {
			controlcelular=1;
		}
		if(controlcelular==1) {
			printf("\nDato invalido!\n . Ingrese numeros unicamente sin espacios\n . 10 digitos\n");
		}
	} 
	
	if(controlcelular==0) {
		pusuario=fopen("usuarios.dat","rb");
        if(pusuario!=NULL) {
			fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
			while(!feof(pusuario)) {
				if(strcmp(usuarios.telefono,telefonoaux)==0) {
				controlcelular=1;
				printf("\nNumero existente, intente de nuevo\n");
			}
            fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
			}
			fclose(pusuario);
		} 
		else {
			printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	    }
	}
return(controlcelular);
}
	
int incrementocvu_usuario() {
	FILE *pusuario;
	int aux=0;
	
	pusuario=fopen("usuarios.dat","rb");
	if(pusuario!=NULL) {
		fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
		while(!feof(pusuario)) {
			aux=usuarios.cvu.ncuenta;
			fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
		}
		fclose(pusuario);
	}
    else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	} 
return(aux);
}

void acceso_cuenta() {
	FILE *paccesocuenta;
	char cuilaux[50],contraaux[30];
	int encontro=0,i,bandera=1,bandera1=1;
	
	printf("\n--------------------------\n\t INICIAR SESION\n--------------------------\n");
	printf("\n- CUIL/CUIT: ");
	fgets(cuilaux,50,stdin);
	fflush(stdin); 
	while(bandera==1) { 
		bandera=0;
	    i=0;
	 	while(i<=49 && bandera!=1 && cuilaux[i]!='\n') {
			if (cuilaux[i]!='0' && cuilaux[i]!='1' && cuilaux[i]!='2' && cuilaux[i]!='3' && cuilaux[i]!='4' && cuilaux[i]!='5' && cuilaux[i]!='6' && cuilaux[i]!='7' && cuilaux[i]!='8' && cuilaux[i]!='9') {
				bandera=1;
			}
			i++;
		} 
	    if(i!=11) {
			bandera=1;
	    }
		if(bandera==1) {
			printf("\nDato invalido!\n . Unicamente numeros, sin separacion entre los digitos.\n . 11 digitos\n");
			printf("\n- CUIL/CUIT: ");
			fgets(cuilaux,50,stdin);
			fflush(stdin);
		}
	}
	
	printf("\n- CONTRASENIA: ");
	fgets(contraaux,30,stdin);
	fflush(stdin);
	while(bandera1==1) { 
	    bandera1=0;
	    i=0;
	while(i<21 && contraaux[i]!='\n' && contraaux[i]!=' ') {
		i++;  
	}
	if(i<6 || i>21) {
		bandera1=1;
	}
	if(bandera1==1) {
		printf("\nDato invalido!\n\n");
		printf("\n- CONTRASENIA: ");
			fgets(contraaux,30,stdin);
			fflush(stdin);
	}
}
	paccesocuenta = fopen ("usuarios.dat", "rb");
	if(paccesocuenta != NULL) {
		fread(&usuarios, sizeof(struct usuarios_str),1, paccesocuenta);
	 	while (!feof(paccesocuenta)) {
			if (strcmp(cuilaux, usuarios.cuil)==0 && strcmp(contraaux,usuarios.contra)==0){
				encontro=1;
				fseek(paccesocuenta, sizeof(struct usuarios_str), SEEK_END);	
			}
			fread(&usuarios, sizeof(struct usuarios_str), 1, paccesocuenta);	
		}
		fclose(paccesocuenta);
	}
	else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
	if(encontro == 1) {
		printf("\n---------- ACCESO EXITOSO ----------\n");
		printf("\n---------- GESTION DE CUENTA ----------\n");

	 	gestion_cuenta(cuilaux);
	} 
	else {
		printf("\n********* Cuil o contrasenia incorrecta *********\n");
		printf("\n---------- VOLVIO AL MENU PRINCIPAL ----------\n");		
	}
}

void gestion_cuenta(char cuilaux[]) {
	char opcion[5];
	int controlbucle=0;
	
	while(controlbucle!=1) {
		printf("\n1) Realizar operaciones\n2) Consultas\n3) Salir de la cuenta y volver al menu principal\n");
        printf("\nElija una opcion: ");
        fgets(opcion,5,stdin);
        fflush(stdin);
		if (opcion[0]=='1' && opcion[1]=='\n') {
			printf("\n---------- OPERACIONES ----------\n");
			usuario_operaciones(cuilaux);
		}
		if (opcion[0]=='2' && opcion[1]=='\n') {
			printf("\n---------- CONSULTAS ----------\n");
			consultas_usuarios(cuilaux);
		}
		if (opcion[0]=='3' && opcion[1]=='\n'){
			printf("\n---------- VOLVIO AL MENU PRINCIPAL ----------\n");
			controlbucle=1;
		}
        if ((opcion[0]!='1' && opcion[0]!='2' && opcion[0]!='3') || opcion[1]!='\n') {
			printf("\nOpcion incorrecta, intente nuevamente\n");
		}
	} 	   
}

void usuario_operaciones(char cuilaux[]) {
	char opcion[5];
    int controlbucle=0;
    
    while(controlbucle!=1) {
		printf("\n1) Ingresar dinero a cuenta\n2) Transferencias\n3) Pagar a externos\n4) Volver a gestion de cuenta\n");
		printf("\nElija una opcion: ");
		fgets(opcion,5,stdin);
		fflush(stdin);
		if(opcion[0]=='1' && opcion[1]=='\n') {
			printf("\n---------- INGRESAR DINERO ----------\n");
			ingresar_dinero(cuilaux);
		}
		if(opcion[0]=='2' && opcion[1]=='\n') {
			printf("\n---------- TRANSFERENCIAS ----------\n");
			transferencia(cuilaux);
		}
		if(opcion[0]=='3' && opcion[1]=='\n') {
			printf("\n---------- PAGAR A EXTERNOS ----------\n");
			pagar_servicios(cuilaux);
		}
		if(opcion[0]=='4' && opcion[1]=='\n') {
			printf("\n---------- VOLVIO A GESTION DE CUENTA ----------\n");
			controlbucle=1;
		}
		if((opcion[0]!='1' && opcion[0]!='2' && opcion[0]!='3' && opcion[0]!='4') || opcion[1]!='\n') {
			printf("\nDatos invalidos, intente nuevamente!\n");
		}
	}
}

void ingresar_dinero(char cuilaux[]) {
	FILE *pmovimiento,*pusuario,*pmovtxt;
	float monto=0,controlfecha=0,IIBBAUX=0; 
	char fecha[50],mesc[3],diac[3],movimientostxt[50];
	int dia,mes,anio,tipoiva;
	
	if((pmovimiento=fopen("movimientos.dat","a+b"))!=NULL){
	if((pusuario=fopen("usuarios.dat","r+b"))!=NULL){
		
		monto=control_monto();
		
		
		fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
		while(!feof(pusuario)){
			if(strcmp(cuilaux,usuarios.cuil)==0){
				tipoiva=usuarios.condicion_iva;
				if(tipoiva==1 || tipoiva==2 || tipoiva==7) { //calculo la retencion//
				IIBBAUX=monto*0.05;
			}
			else {
				IIBBAUX=0;
			}
				usuarios.saldo=usuarios.saldo+monto-(IIBBAUX);
				fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR);
				fwrite(&usuarios,sizeof(struct usuarios_str),1,pusuario);
				fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
			}
			fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
		}
		
		fclose(pusuario);
	}
	else{
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
		while(controlfecha==0){
			controlfecha=0;
			printf("\nFecha(aaaa/mm/dd): ");
			fgets(fecha,50,stdin);
			fflush(stdin);
			if(strlen(fecha)==11){
				if(fecha[0]=='2' && fecha[1]=='0' && fecha[2]=='2' && fecha[3]=='4' && fecha[4]=='/'){
					if((fecha[5]=='0' && (fecha[6]>='1' && fecha[6]<='9')) || (fecha[5]=='1' && (fecha[6]>='0' && fecha[6]<='2')) && fecha[7]=='/'){
						if(((fecha[8]>='0' && fecha[8]<='2') && (fecha[9]>='0' && fecha[9]<='9'))|| (fecha[8]=='3' && (fecha[9]=='0' || fecha[9]=='1'))){
							controlfecha=1;
						}
					}
				}
			}
			if(controlfecha==0){
				printf("\nFecha invalida, formato (aaaa/mm/dd)\n");
			}
		}
		mesc[0]=fecha[5];
		mesc[1]=fecha[6];
		diac[0]=fecha[8];
		diac[1]=fecha[9]; 
		mes=atoi(mesc);
		dia=atoi(diac); 
		
		movimientos.IIBB=IIBBAUX;		
		movimientos.tipo=1;
		movimientos.monto=monto;
		movimientos.dia=dia;
		movimientos.mes=mes;
		anio=2024;
		movimientos.anio=anio;
		strcpy(movimientos.cuil_emisor,cuilaux);
		fwrite(&movimientos,sizeof(movimiento_str),1,pmovimiento);
		fclose(pmovimiento);
	}
	else{
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
	//txt
	strcpy(movimientostxt,"movimientos_");
	strncat(movimientostxt,cuilaux,11);
	strcat(movimientostxt,".txt");
	
	pmovtxt=fopen(movimientostxt,"a");
	if(pmovtxt!=NULL) {
		fprintf(pmovtxt,"\n------------------- INGRESO DE DINERO --------------------\n");
		fprintf(pmovtxt,"Monto: $%.2f \n",monto);
		anio=2024;
		fprintf(pmovtxt,"Fecha de ingreso: %d/%d/%d",anio,mes,dia);
		fprintf(pmovtxt,"\n----------------------------------------------------------\n");
		fclose(pmovtxt);
	}
	printf("\n---------- INGRESO EXITOSO ----------\n");
	printf("\n---------- VOLVIO A OPERACIONES ----------\n");		
}

float control_monto() {
	int control=0,i=0,cont=0;
	char montoc[50];
	float monto=0;
	
	while(control==0) {
		control=1;
		printf("\nMonto: $");
		fgets(montoc,50,stdin);
		fflush(stdin); 
		if(montoc[0]=='0') {
			control=0;
		}
		i=0;
		cont=0;
		while(i<50 && montoc[i]!='\n' && control==1) {
			if(montoc[i]=='.') {
				cont++;
			}
			if((montoc[i]!='0' && montoc[i]!='1' && montoc[i]!='2' && montoc[i]!='3' && montoc[i]!='4' && montoc[i]!='5' && montoc[i]!='6' && montoc[i]!='7' && montoc[i]!='8' && montoc[i]!='9' && montoc[i]!='.') || cont==2) {
				control = 0;
			}
			i++;
		}
		if(control==1) {
			monto=atof(montoc);
		}
		if(monto<=0 || monto>50000000) {
			control=0;
		}
		if(control==0) {
			printf("\nIngrese un numero valido mayor a 0 y sin cero inicial.\n");
		}
	}
return monto;
}

void transferencia(char cuilaux[]) {
	FILE *pusuario;
	char cuiltransferencia[50],opcion[5];
	int controlbucle=0;
	
	pusuario=fopen("usuarios.dat","rb");
	if (pusuario!=NULL) {
		while(controlbucle!=1) {
			printf("\n1) TRANSFERIR POR CBU/CVU\n2) ALIAS\n3) VOLVER A OPERACIONES\n");
            printf("\nElija una opcion: ");
            fgets(opcion,5,stdin); 
            fflush(stdin);
            if(opcion[0]=='1' && opcion[1]=='\n') {
				printf("\n---------- TRANSFERENCIAS CBU/CVU ----------\n");
			 	transferencia_cbu_cvu(cuilaux);
			} 
		    if(opcion[0]=='2' && opcion[1]=='\n') {
				printf("\n---------- TRANSFERENCIA ALIAS ----------\n");
				alias_usuario(cuilaux);
		    }   
		    if(opcion[0]=='3' && opcion[1]=='\n') {
				printf("\n---------- VOLVIO A OPERACIONES ----------\n");
				controlbucle=1;
		    }
			if((opcion[0]!='1' && opcion[1]!='\n') || (opcion[0]!='2' && opcion[1]!='\n') || (opcion[0]!='3' && opcion[1]!='\n')) {
				printf("\nOpcion incorrecta, intente nuevamente!\n");
			}
		}
    }
}

void transferencia_cbu_cvu(char cuilaux[]) {
	char opcion[5];
    int controlbucle=0;
	
	while(controlbucle!=1) {
		printf("\n1) Transferir a cuenta de banco\n2) Transferir a cuenta digital\n3) Volver a opciones de transferencia\n");
        printf("\nElija una opcion: ");
        fgets(opcion,5,stdin);
        fflush(stdin);
		if(opcion[0]=='1' && opcion[1]=='\n') {
			t_cbu(cuilaux);
		}
        if(opcion[0]=='2' && opcion[1]=='\n') {
			t_cvu(cuilaux);
		}
		if(opcion[0]=='3' && opcion[1]=='\n') {
			printf("\n---------- VOLVIO A OPCIONES DE TRANSFERENCIA ----------\n");
			controlbucle=1;
		}
		if((opcion[0]!='1' && opcion[1]!='\n') || (opcion[0]!='2' && opcion[1]!='\n') || (opcion[0]!='3' && opcion[1]!='\n')) {
			printf("\nOpcion incorrecta, intente nuevamente!\n");
		}
    }
}

void t_cbu(char cuilaux[]) {
	FILE *pusuario,*pmovimiento,*pmovtxt,*pbanco;
    int ncuenta,encontrocuenta=0,saldosuficiente=0,controlfecha=0,dia,mes,anio,controlcbu=0,i=0,ncuentaemisor;
    float monto,IIBBAUX=0;
    char cuilatransferir[50],movimientostxt[50],fecha[50],mesc[3],diac[3],ncuentac[50],nombrereceptor[50],nombremisor[50];
     
    pbanco=fopen("cuenta_bancos.dat","rb");
    if(pbanco!=NULL) {
    	while(controlcbu!=1) {
    		i=0;
    		controlcbu=1;
			printf("\nIngrese numero de cuenta CBU: ");
			fgets(ncuentac,50,stdin);
			fflush(stdin);
			while(i<=49 && controlcbu!=0 && ncuentac[i]!='\n') {
				if(ncuentac[i]!='1' && ncuentac[i]!='2' && ncuentac[i]!='3' && ncuentac[i]!='4' && ncuentac[i]!='4' && ncuentac[i]!='5' && ncuentac[i]!='6' && ncuentac[i]!='7' && ncuentac[i]!='8' && ncuentac[i]!='9'){
					controlcbu=0;
					printf("\nCBU invalido, intente nuevamente\n");
				}
				i++;
			}
		}
		ncuenta=atoi(ncuentac);
		
	    fread(&cuentabanco,sizeof(struct cuentabanco_str),1,pbanco);
	    while(!feof(pbanco)) {
			if(ncuenta==cuentabanco.cbu.ncuenta) {
				encontrocuenta=1;
				strcpy(cuilatransferir,cuentabanco.cuil);
				fseek(pbanco,sizeof(struct cuentabanco_str),SEEK_END);
			}
	        fread(&cuentabanco,sizeof(struct cuentabanco_str),1,pbanco);
		}
    	fclose(pbanco);
	}
    else{
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
	
	if(encontrocuenta==0) {
		printf("\n********* Cuenta de banco inexistente *********\n");
		printf("\n---------- VOLVIO A MENU CBU/CVU ----------\n");
	} 
	if(encontrocuenta==1) {
		pusuario = fopen ("usuarios.dat", "rb");
		if (pusuario != NULL) {
			
			monto=control_monto();
			
	    	fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
	 	    while(!feof(pusuario)) {
				if(strcmp(cuilaux,usuarios.cuil)==0) {
					if(monto>usuarios.saldo) {
						saldosuficiente=-1;
						printf("\n********* Saldo insuficiente *********\n");
						printf("\n---------- VOLVIO A MENU CBU/CVU ----------\n");
					}
					if(monto<=usuarios.saldo) {
						saldosuficiente=1;
					}
			   }
	 	    	fread(&usuarios, sizeof(struct usuarios_str),1,pusuario); 
			}
			fclose(pusuario);
		} 
		else {
			printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	    }
		
		if(saldosuficiente==1) {
			pusuario = fopen ("usuarios.dat", "r+b");
			if (pusuario != NULL) {
				fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				while (!feof(pusuario)) {
					if (strcmp(cuilaux,usuarios.cuil)==0) { 
					    ncuentaemisor=usuarios.cvu.ncuenta;
					    strcpy(nombremisor,usuarios.nombre_completo);
						usuarios.saldo=usuarios.saldo-monto; // descuenta el saldo de la cuenta del emisor //
						fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR);
						fwrite(&usuarios, sizeof(struct usuarios_str),1,pusuario); // modifica
						fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
					}
					fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				}
				fclose(pusuario);
			} 
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
			}
			
			pmovimiento=fopen("movimientos.dat","ab");
			if(pmovimiento!=NULL) {
				movimientos.tipo=2;
	            movimientos.monto=monto;
	            movimientos.IIBB=0;
	            strcpy(movimientos.cuil_emisor,cuilaux);
	            strcpy(movimientos.cuil_receptor,cuilatransferir);
	            while(controlfecha==0) {
					controlfecha=0;
					printf("\nFecha(aaaa/mm/dd): ");
					fgets(fecha,50,stdin);
					fflush(stdin);
					if(strlen(fecha)==11) {
						if(fecha[0]=='2' && fecha[1]=='0' && fecha[2]=='2' && fecha[3]=='4' && fecha[4]=='/') {
							if((fecha[5]=='0' && (fecha[6]>='1' && fecha[6]<='9')) || (fecha[5]=='1' && (fecha[6]>='0' && fecha[6]<='2')) && fecha[7]=='/') {
								if(((fecha[8]>='0' && fecha[8]<='2') && (fecha[9]>='0' && fecha[9]<='9'))|| (fecha[8]=='3' && (fecha[9]=='0' || fecha[9]=='1'))) {
									controlfecha=1;
								}
							}
						}
					}
					if(controlfecha==0) {
							printf("\nFecha invalida, formato (aaaa/mm/dd)\n");
						}
				}  
				mesc[0]=fecha[5];
				mesc[1]=fecha[6];
				diac[0]=fecha[8];
				diac[1]=fecha[9]; 
				mes=atoi(mesc);
				dia=atoi(diac);
					
				movimientos.anio=anio;
				movimientos.mes=mes;
				movimientos.dia=dia;
					
				fwrite(&movimientos,sizeof(struct movimiento_str),1,pmovimiento); //carga con fwrite en movimientos
				fclose(pmovimiento);
			}  
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	        } 
	            
	        
	        
	        pusuario = fopen ("usuarios.dat", "rb");
		    if (pusuario != NULL) { 
		      fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				while (!feof(pusuario)) { 
				  if (strcmp(cuilatransferir,usuarios.cuil)==0) { 
				    if (usuarios.condicion_iva==1 || usuarios.condicion_iva==2 || usuarios.condicion_iva==7) { 
				      IIBBAUX=monto*0.05;
					}  
					 strcpy(nombrereceptor,usuarios.nombre_completo);
					 usuarios.saldo=usuarios.saldo+(monto-IIBBAUX);
					 fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR);
					 fwrite(&usuarios, sizeof(struct usuarios_str),1,pusuario); // modifica
					 fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
				  }
				  fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				}
		      
		      fclose(pusuario);
			}
			 else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	        }
	        
	        //cargar en txt del emisor
	        strcpy(movimientostxt,"movimientos_");
	        strncat(movimientostxt,cuilaux,11);
	        strcat(movimientostxt,".txt");
	             
	        pmovtxt=fopen(movimientostxt,"a");
			if(pmovtxt!=NULL) {
				fprintf(pmovtxt,"\n------------------- TRANSFERENCIA ENVIADA ------------\n");
				fprintf(pmovtxt,"Monto: $%.2f \n",monto);
				fprintf(pmovtxt,"Nombre receptor: %s \n",nombrereceptor);
				anio=2024;
			    fprintf(pmovtxt,"Fecha de transferencia: %d/%d/%d \n",anio,mes,dia);
			    if(ncuenta<10) {
					fprintf(pmovtxt,"CBU RECEPTOR: 28559007000000000000%d3\n",ncuenta);
				}
			    if(ncuenta>=10 && ncuenta<100) { 
			        fprintf(pmovtxt,"CBU RECEPTOR: 2855900700000000000%d3\n",ncuenta);
				}
			    if(ncuenta>=100 && ncuenta<1000) { 
			        fprintf(pmovtxt,"CBU RECEPTOR: 285590070000000000%d3\n",ncuenta);
				}
				if(ncuenta>=1000 && ncuenta<10000) { 
				    fprintf(pmovtxt,"CBU RECEPTOR: 28559007000000000%d3\n",ncuenta);
				}
				fprintf(pmovtxt,"------------------------------------------------------\n");
			    fclose(pmovtxt);
			}
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	        } 
	        
	        
	        //cargar en txt del receptor
	        strcpy(movimientostxt,"movimientos_");
	        strncat(movimientostxt,cuilatransferir,11);
	        strcat(movimientostxt,".txt"); 
	        
	        pmovtxt=fopen(movimientostxt,"a");
			if(pmovtxt!=NULL) { 
			  
			  fprintf(pmovtxt,"\n------------------- TRANSFERENCIA RECIBIDA ---------------\n");
			    fprintf(pmovtxt,"Monto: $%.2f \n",monto);
			    fprintf(pmovtxt,"Retencion de Ingresos Brutos: $%.2f\n",IIBBAUX);
			    //anio=2024;
			    fprintf(pmovtxt,"Fecha de transferencia: %d/%d/%d \n",anio,mes,dia);
			    fprintf(pmovtxt,"\nNOMBRE EMISOR: %s\n",nombremisor);
			    fprintf(pmovtxt,"CUIL/CUIT EMISOR: %s\n",cuilaux);
			    if(ncuentaemisor<10) {
					fprintf(pmovtxt,"CVU EMISOR: 00000031000000000000%d2\n",ncuentaemisor);
				}
				if(ncuentaemisor>=10 && ncuentaemisor<100) { 
				    fprintf(pmovtxt,"CVU EMISOR: 0000003100000000000%d2\n",ncuentaemisor);
				}
			    if(ncuentaemisor>=100 && ncuentaemisor<1000) { 
			        fprintf(pmovtxt,"CVU EMISOR: 000000310000000000%d2\n",ncuentaemisor);
				}
			    if(ncuentaemisor>=1000 && ncuentaemisor<10000) { 
			        fprintf(pmovtxt,"CVU EMISOR: 00000031000000000%d2\n",ncuentaemisor);
				}
				fprintf(pmovtxt,"----------------------------------------------------------\n");
			  
			  fclose(pmovtxt);
			}
			 else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	        } 
	        
			printf("\n--------- TRANSFERENCIA EXITOSA ---------\n");
			printf("\n---------- VOLVIO A MENU CBU/CVU ----------\n");
		}
	}    
}

void t_cvu(char cuilaux[]) {
	FILE *pusuario,*pmovimiento,*pmovtxt;
    float monto,IIBBAUX;
    int ncuenta,encontrocuenta=0,tipoiva,saldosuficiente=0,controlfecha=0,dia,mes,anio,ncuentaemisor,ncuentareceptor,controlcvu=0,i;
    char cuilatransferir[50],movimientostxt[50],fecha[50], mesc[3],diac[3],nombremisor[50],nombrereceptor[50],ncuentac[50];
      
    pusuario = fopen ("usuarios.dat", "rb"); //abre el archivo de tipo lectura
	if(pusuario != NULL) {
		while(controlcvu!=1) {
    		i=0;
    		controlcvu=1;
			printf("\nIngrese numero de cuenta CVU: ");
			fgets(ncuentac,50,stdin);
			fflush(stdin);
			while(i<=49 && controlcvu!=0 && ncuentac[i]!='\n') {
				if(ncuentac[i]!='1' && ncuentac[i]!='2' && ncuentac[i]!='3' && ncuentac[i]!='4' && ncuentac[i]!='4' && ncuentac[i]!='5' && ncuentac[i]!='6' && ncuentac[i]!='7' && ncuentac[i]!='8' && ncuentac[i]!='9'){
					controlcvu=0;
					printf("\nCVU invalido, intente nuevamente\n");
				}
				i++;
			}
		}
		ncuenta=atoi(ncuentac);
		
		fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
		while(!feof(pusuario)) {
			if(ncuenta==usuarios.cvu.ncuenta) {
				encontrocuenta=1;
				tipoiva=usuarios.condicion_iva; // obtengo su condicion ante el iva
				strcpy(cuilatransferir,usuarios.cuil); // obtengo el cuil/cuit del receptor
			}
			fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
		}
		fclose(pusuario);
	}  
	else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
	    
	if(encontrocuenta==0) {
		printf("\n********* Cuenta digital inexistente *********\n");
		printf("\n---------- VOLVIO A MENU CBU/CVU ----------\n");
	}    
	if(strcmp(cuilatransferir,cuilaux)==0) {
		encontrocuenta=0;
	    printf("\n********* No es posible transferir dinero a su propia cuenta *********\n");
		printf("\n---------- VOLVIO A MENU CBU/CVU ----------\n");
	}
	if(encontrocuenta==1) {
		pusuario = fopen ("usuarios.dat", "rb"); //abre el archivo de tipo lectura
		if(pusuario != NULL) {
			
			monto=control_monto();
			
	        fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
			while(!feof(pusuario)) {
				if(strcmp(cuilaux,usuarios.cuil)==0) {
					if(monto>usuarios.saldo) {
						saldosuficiente=-1;
						printf("\n********* Saldo insuficiente *********\n");
						printf("\n---------- VOLVIO A MENU CBU/CVU ----------\n");
					}  
					if(monto<=usuarios.saldo) {
						saldosuficiente=1;
					}
			   }
	 	       fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
			}
			fclose(pusuario);
		} 
		else {
			printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	    }
	    if(saldosuficiente==1) {
			pusuario = fopen ("usuarios.dat", "r+b"); //abre el archivo usuarios.dat para modificacion de saldo de emisor //
			if(pusuario != NULL) {
				fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				while(!feof(pusuario)) {
					if(strcmp(cuilaux,usuarios.cuil)==0) {
						usuarios.saldo=usuarios.saldo-monto; // descuenta el saldo de la cuenta del emisor //
						strcpy(nombremisor,usuarios.nombre_completo);
						ncuentaemisor=usuarios.cvu.ncuenta;
						fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR);
						fwrite(&usuarios, sizeof(struct usuarios_str),1,pusuario); // modifica
						fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
					}
					fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				}
				fclose(pusuario);
			}
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
			}
			
			if(tipoiva==1 || tipoiva==2 || tipoiva==7) { //calculo la retencion//
				IIBBAUX=monto*0.05;
			}
			else {
				IIBBAUX=0;
			}
			pusuario = fopen ("usuarios.dat", "r+b"); //abre el archivo usuarios.dat para modificacion de saldo del receptor //
			if(pusuario != NULL) {
				fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				while (!feof(pusuario)) {
					if(strcmp(cuilatransferir,usuarios.cuil)==0) {
						usuarios.saldo=usuarios.saldo+(monto-IIBBAUX); // se le suma lo recibido al receptor
						strcpy(nombrereceptor,usuarios.nombre_completo);
						ncuentareceptor=usuarios.cvu.ncuenta; 
						fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR); 
						fwrite(&usuarios, sizeof(struct usuarios_str),1,pusuario); // modifica
						fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
					}
					fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				}
				fclose(pusuario);
			}
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
			}
			pmovimiento=fopen("movimientos.dat","ab");
			if(pmovimiento!=NULL) {
				movimientos.tipo=2;
				movimientos.monto=monto;
				movimientos.IIBB=IIBBAUX;
				strcpy(movimientos.cuil_emisor,cuilaux);
				strcpy(movimientos.cuil_receptor,cuilatransferir);
				//controlar que ingrese bien la fecha //
				while(controlfecha==0) {
					controlfecha=0;
					printf("\nFecha(aaaa/mm/dd): ");
					fgets(fecha,50,stdin);
					fflush(stdin);
					if(strlen(fecha)==11) {
						if(fecha[0]=='2' && fecha[1]=='0' && fecha[2]=='2' && fecha[3]=='4' && fecha[4]=='/') {
							if((fecha[5]=='0' && (fecha[6]>='1' && fecha[6]<='9')) || (fecha[5]=='1' && (fecha[6]>='0' && fecha[6]<='2')) && fecha[7]=='/') {
								if(((fecha[8]>='0' && fecha[8]<='2') && (fecha[9]>='0' && fecha[9]<='9'))|| (fecha[8]=='3' && (fecha[9]=='0' || fecha[9]=='1'))) {
									controlfecha=1;
								}
							}
						}
					}
					if(controlfecha==0) {
						printf("\nFecha invalida, formato (aaaa/mm/dd)\n");
					}
				} 
				mesc[0]=fecha[5];
				mesc[1]=fecha[6];
				diac[0]=fecha[8];
				diac[1]=fecha[9]; 
				mes=atoi(mesc);
				dia=atoi(diac);
				
				anio=2024;	
				movimientos.anio=anio;
				movimientos.mes=mes;
				movimientos.dia=dia;
	            
				fwrite(&movimientos,sizeof(struct movimiento_str),1,pmovimiento); //carga con fwrite en movimientos
				fclose(pmovimiento);
			}  
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	        }
			//cargar en el txt del receptor //
			strcpy(movimientostxt,"movimientos_");
			strncat(movimientostxt,cuilatransferir,11);
			strcat(movimientostxt,".txt");
			    
			pmovtxt=fopen(movimientostxt,"a");
			if(pmovtxt!=NULL) { 
				fprintf(pmovtxt,"\n------------------- TRANSFERENCIA RECIBIDA ---------------\n");
			    fprintf(pmovtxt,"Monto: $%.2f \n",monto);
			    fprintf(pmovtxt,"Retencion de Ingresos Brutos: $%.2f\n",IIBBAUX);
			    //anio=2024;
			    fprintf(pmovtxt,"Fecha de transferencia: %d/%d/%d \n",anio,mes,dia);
			    fprintf(pmovtxt,"\nNOMBRE EMISOR: %s\n",nombremisor);
			    fprintf(pmovtxt,"CUIL/CUIT EMISOR: %s\n",cuilaux);
			    if(ncuentaemisor<10) {
					fprintf(pmovtxt,"CVU EMISOR: 00000031000000000000%d2\n",ncuentaemisor);
				}
				if(ncuentaemisor>=10 && ncuentaemisor<100) { 
				    fprintf(pmovtxt,"CVU EMISOR: 0000003100000000000%d2\n",ncuentaemisor);
				}
			    if(ncuentaemisor>=100 && ncuentaemisor<1000) { 
			        fprintf(pmovtxt,"CVU EMISOR: 000000310000000000%d2\n",ncuentaemisor);
				}
			    if(ncuentaemisor>=1000 && ncuentaemisor<10000) { 
			        fprintf(pmovtxt,"CVU EMISOR: 00000031000000000%d2\n",ncuentaemisor);
				}
				fprintf(pmovtxt,"----------------------------------------------------------\n");
			    fclose(pmovtxt);
			}
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	        }
			// cargar en txt del emisor //
	        strcpy(movimientostxt,"movimientos_");
	        strncat(movimientostxt,cuilaux,11);
	        strcat(movimientostxt,".txt");
	             
	        pmovtxt=fopen(movimientostxt,"a");
			if(pmovtxt!=NULL) {
				fprintf(pmovtxt,"\n------------------- TRANSFERENCIA ENVIADA ----------------\n");
			    fprintf(pmovtxt,"Monto: $%.2f \n",monto);
			    anio=2024;
			    fprintf(pmovtxt,"Fecha de transferencia: %d/%d/%d \n",anio,mes,dia);
			    fprintf(pmovtxt,"\nNOMBRE DE RECEPTOR: %s\n",nombrereceptor);
			    fprintf(pmovtxt,"CUIL/CUIT RECEPTOR: %s\n",cuilatransferir);   
			    if(ncuentareceptor<10) {
					fprintf(pmovtxt,"CVU RECEPTOR: 00000031000000000000%d2\n",ncuentareceptor);
				}
			    if(ncuentareceptor>=10 && ncuentareceptor<100) { 
			        fprintf(pmovtxt,"CVU RECEPTOR: 0000003100000000000%d2\n",ncuentareceptor);
				}
			    if(ncuentareceptor>=100 && ncuentareceptor<1000) { 
			        fprintf(pmovtxt,"CVU RECEPTOR: 000000310000000000%d2\n",ncuentareceptor);
				}
				if(ncuentareceptor>=1000 && ncuentareceptor<10000) { 
				    fprintf(pmovtxt,"CVU RECEPTOR: 00000031000000000%d2\n",ncuentareceptor);
				}
				fprintf(pmovtxt,"----------------------------------------------------------\n");
				fclose(pmovtxt);
			}
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	        }
		    printf("\n--------- TRANSFERENCIA EXITOSA ---------\n");
			printf("\n---------- VOLVIO A MENU CBU/CVU ----------\n");
		}
	}    
}

void alias_usuario(char cuilaux[]) {
	FILE *pusuario,*pmovimiento,*pmovtxt;
    char aliasaux[50],cuilatransferir[50],movimientostxt[50],opcion[5],fecha[50],nombremisor[50],nombrereceptor[50],mesc[3],diac[3];
    int tipoatransferir=0,encontro=0,control=0,saldosuficiente=0,anio=2024,mes,dia,controlbucle=0,controlfecha=0,ncuentaemisor,ncuentareceptor,i; 
    float monto,IIBBAUX=0;
	
	while(control==0) {
		encontro=0;
		pusuario = fopen ("usuarios.dat", "rb"); //abre el archivo de tipo lectura
		if(pusuario != NULL) {
			printf("\nALIAS: ");
			fgets(aliasaux,50,stdin);
			fflush(stdin);
			fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
			while(!feof(pusuario)) {
				if(strcmp(usuarios.alias,aliasaux)==0) { //si encuentra //
					strcpy(cuilatransferir,usuarios.cuil);  //obtengo el cuil //
					tipoatransferir=usuarios.condicion_iva; //obtengo el tipo para despues comparar //
					encontro=1;
				}
				fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
			}
			fclose(pusuario);
		} 
		else {
			printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	    } 
	    if(strcmp(cuilatransferir,cuilaux)==0) {
			encontro=0;
			printf("\n********* No es posible transferir dinero a su propia cuenta *********\n");
		}  
	    if(encontro==0) {
			controlbucle=0;
			printf("\n********* Alias invalido *********\n");
			while(controlbucle!=1) {
				printf("\n1) Intente nuevamente\n2) Volver a opciones de transferencia\n");
				printf("\nElija una opcion: ");
				fgets(opcion,5,stdin);            // si elije 1 el bucle se reinicia ya que control sigue siendo 0
				fflush(stdin);
				if ((opcion[0]=='1' && opcion[1]=='\n') || (opcion[0]=='2' && opcion[1]=='\n')) {
					controlbucle=1;
				}
				if(opcion[0]=='2' && opcion[1]=='\n') {
					printf("\n---------- VOLVIO A OPCIONES DE TRANSFERENCIA ----------\n");
					control=1;
				}
			}
		}
	    if(encontro==1) {
			pusuario = fopen ("usuarios.dat", "rb"); //abre el archivo de tipo lectura
			if(pusuario != NULL) {
				
				monto=control_monto();
				
				fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
				while(!feof(pusuario)) {
					if(strcmp(cuilaux,usuarios.cuil)==0) {
						if(monto>usuarios.saldo) {
							saldosuficiente=-1;
						}
						if(monto<=usuarios.saldo) {
							saldosuficiente=1;
						}
					}
					fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
				}
				fclose(pusuario);
			}
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
			}
			if(saldosuficiente==-1) { 
				printf("\n********* Saldo insuficiente *********\n");
				printf("\n---------- VOLVIO A OPCIONES DE TRANSFERENCIA ----------\n");
				control=1;
			}
			if(saldosuficiente==1) {
				pusuario = fopen ("usuarios.dat", "r+b"); //abre el archivo usuarios.dat para modificacion de saldo de emisor //
				if (pusuario != NULL) {
					fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
					while (!feof(pusuario)) {
						if (strcmp(cuilaux,usuarios.cuil)==0) {
							usuarios.saldo=usuarios.saldo-monto; // descuenta el saldo de la cuenta del emisor //
							strcpy(nombremisor,usuarios.nombre_completo); // obtengo el nombre del emisor para imprimir despues en el txt del receptor
							ncuentaemisor=usuarios.cvu.ncuenta; // obtengo el numero de cuenta del emisor para imprimir despues en el txt del receptor
							fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR); 
							fwrite(&usuarios, sizeof(struct usuarios_str),1,pusuario); // modifica
							fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
						}
						fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
					}
					fclose(pusuario);
				} 
				else {
					printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
				}
				if(tipoatransferir==1 || tipoatransferir==2 || tipoatransferir==7) { //calculo la retencion//
					IIBBAUX=monto*0.05;
				}
				else {
					IIBBAUX=0;
				}
				
				pusuario = fopen ("usuarios.dat", "r+b"); //abre el archivo usuarios.dat para modificacion de saldo del receptor //
				if(pusuario != NULL) {
					fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
					while(!feof(pusuario)) { 
						if(strcmp(cuilatransferir,usuarios.cuil)==0) {
							usuarios.saldo=usuarios.saldo+(monto-IIBBAUX); // se le suma lo recibido al receptor
							strcpy(nombrereceptor,usuarios.nombre_completo); // obtengo el nombre del receptor para despues imprimir en el txt de emisor
							ncuentareceptor=usuarios.cvu.ncuenta; // obtengo el numero de cuenta del receptor para despues imprimir en el txt del emisor
							fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR); 
							fwrite(&usuarios, sizeof(struct usuarios_str),1,pusuario); // modifica
							fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
						}
						fread(&usuarios, sizeof(struct usuarios_str),1,pusuario);
					}
					fclose(pusuario);
				} 
				else {
					printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
				}
				
				pmovimiento=fopen("movimientos.dat","ab");
	            if(pmovimiento!=NULL) {
					movimientos.tipo=2;
					movimientos.monto=monto;
					movimientos.IIBB=IIBBAUX;
					strcpy(movimientos.cuil_emisor,cuilaux);
					strcpy(movimientos.cuil_receptor,cuilatransferir);
					//controlar que ingrese bien la fecha //
					while(controlfecha==0) {
						controlfecha=0;
						printf("\nFecha(aaaa/mm/dd): ");
						fgets(fecha,50,stdin);
						fflush(stdin);
						if(strlen(fecha)==11) {
							if(fecha[0]=='2' && fecha[1]=='0' && fecha[2]=='2' && fecha[3]=='4' && fecha[4]=='/') {
								if((fecha[5]=='0' && (fecha[6]>='1' && fecha[6]<='9')) || (fecha[5]=='1' && (fecha[6]>='0' && fecha[6]<='2')) && fecha[7]=='/') {
									if(((fecha[8]>='0' && fecha[8]<='2') && (fecha[9]>='0' && fecha[9]<='9'))|| (fecha[8]=='3' && (fecha[9]=='0' || fecha[9]=='1'))) {
										controlfecha=1;
									}
								}
							}
						}
						if(controlfecha==0) {
							printf("\nFecha invalida, formato (aaaa/mm/dd)\n");
						}
					}
	                mesc[0]=fecha[5];
					mesc[1]=fecha[6];
					diac[0]=fecha[8];
					diac[1]=fecha[9]; 
					mes=atoi(mesc);
					dia=atoi(diac);
					
					movimientos.anio=anio;
					movimientos.mes=mes;
					movimientos.dia=dia;
					
					fwrite(&movimientos,sizeof(struct movimiento_str),1,pmovimiento); //carga con fwrite en movimientos
					fclose(pmovimiento);
				}  
				else {
					printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	            }
				//cargar en el txt del receptor //
			    strcpy(movimientostxt,"movimientos_");
			    strncat(movimientostxt,cuilatransferir,11);
			    strcat(movimientostxt,".txt");
			    
			    pmovtxt=fopen(movimientostxt,"a");
			    if(pmovtxt!=NULL) {
					fprintf(pmovtxt,"\n------------------- TRANSFERENCIA RECIBIDA ---------------\n");
					fprintf(pmovtxt,"Monto: $%.2f \n",monto);
					fprintf(pmovtxt,"Retencion de Ingresos Brutos: %.2f\n",IIBBAUX);
					//anio=2024;
					fprintf(pmovtxt,"Fecha de transferencia: %d/%d/%d \n",anio,mes,dia);
					fprintf(pmovtxt,"\nNOMBRE EMISOR: %s\n",nombremisor);
					fprintf(pmovtxt,"CUIL/CUIT EMISOR: %s\n",cuilaux);
					if(ncuentaemisor<10) {
						fprintf(pmovtxt,"CVU EMISOR: 00000031000000000000%d2\n",ncuentaemisor);
					}
					if(ncuentaemisor>=10 && ncuentaemisor<100) {
						fprintf(pmovtxt,"CVU EMISOR: 0000003100000000000%d2\n",ncuentaemisor);
					}
					if(ncuentaemisor>=100 && ncuentaemisor<1000) {
						fprintf(pmovtxt,"CVU EMISOR: 000000310000000000%d2\n",ncuentaemisor);
					}
					if(ncuentaemisor>=1000 && ncuentaemisor<10000) {
						fprintf(pmovtxt,"CVU EMISOR: 00000031000000000%d2\n",ncuentaemisor);
					}
					fprintf(pmovtxt,"----------------------------------------------------------\n");
					fclose(pmovtxt);
				}
			    else {
					printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	            } 
	            // cargar en txt del emisor //
	            strcpy(movimientostxt,"movimientos_");
	            strncat(movimientostxt,cuilaux,11);
	            strcat(movimientostxt,".txt");
				
				pmovtxt=fopen(movimientostxt,"a");
			    if(pmovtxt!=NULL) {
					fprintf(pmovtxt,"\n------------------- TRANSFERENCIA ENVIADA ----------------\n");
					fprintf(pmovtxt,"Monto: %.2f \n",monto);
					anio=2024;
					fprintf(pmovtxt,"Fecha de transferencia: %d/%d/%d \n",anio,mes,dia);
					fprintf(pmovtxt,"\nNOMBRE DE RECEPTOR: %s\n",nombrereceptor);
					fprintf(pmovtxt,"CUIL/CUIT RECEPTOR: %s\n",cuilatransferir);   
					if(ncuentareceptor<10) { 
						fprintf(pmovtxt,"CVU RECEPTOR: 00000031000000000000%d2\n",ncuentareceptor);
					}
					if(ncuentareceptor>=10 && ncuentareceptor<100) {
						fprintf(pmovtxt,"CVU RECEPTOR: 0000003100000000000%d2\n",ncuentareceptor);
					}
					if(ncuentareceptor>=100 && ncuentareceptor<1000) {
						fprintf(pmovtxt,"CVU RECEPTOR: 000000310000000000%d2\n",ncuentareceptor);
					}
					if(ncuentareceptor>=1000 && ncuentareceptor<10000) {
						fprintf(pmovtxt,"CVU RECEPTOR: 00000031000000000%d2\n",ncuentareceptor);
					}
					fprintf(pmovtxt,"----------------------------------------------------------\n");
					fclose(pmovtxt);
				}
				else {
					printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	            } 
				printf("\n--------- TRANSFERENCIA EXITOSA ---------\n");
				printf("\n---------- VOLVIO A OPCIONES DE TRANSFERENCIA ----------\n");
				control=1;
		    }
	    }
	} 
} 

void pagar_servicios(char cuilaux[]) {
	char opcion[5];
	int controlbucle=0;
	
	while(controlbucle!=1){
		printf("\n1) Pagar agua\n2) Pagar luz\n3) Pagar telefono/cable\n4) Volver a operaciones\n");
		printf("\nElija una opcion: ");
		fgets(opcion,5,stdin);
		fflush(stdin);
		if(opcion[0]=='1' && opcion[1]=='\n'){
			printf("\n---------- PAGO DE AGUA ----------\n");
			pagos(cuilaux);
			controlbucle=1;
		}
		if(opcion[0]=='2' && opcion[1]=='\n'){
			printf("\n---------- PAGO DE LUZ ----------\n");
			pagos(cuilaux);
			controlbucle=1;
		}
		if(opcion[0]=='3' && opcion[1]=='\n'){
			printf("\n---------- PAGO DE TELEFONO/CABLE ----------\n");
			pagos(cuilaux);
			controlbucle=1;
		}
		if(opcion[0]=='4' && opcion[1]=='\n'){
			printf("\n---------- VOLVIO A OPERACIONES ----------\n");
			controlbucle=1;
		}
		if ((opcion[0]!='1' && opcion[1]!='\n') || (opcion[0]!='2' && opcion[1]!='\n') || (opcion[0]!='3' && opcion[1]!='\n')|| (opcion[0]!='4' && opcion[1]!='\n')){ 
          printf("\nOpcion invalida, intente nuevamente!\n");
	  	}
	} 
}

void pagos(char cuilaux[]) {
	FILE *pmovimiento,*pusuario,*pmovtxt;
	int dia,mes,anio,controlfecha=0,pago=0;
	float monto;
	char fecha[50],mesc[3],diac[3],movimtxt[50];
	
	monto = control_monto();
		
		while(controlfecha==0){
			controlfecha=0;
			printf("\nFecha(aaaa/mm/dd): ");
			fgets(fecha,50,stdin);
			fflush(stdin);
			if(strlen(fecha)==11){
				if(fecha[0]=='2' && fecha[1]=='0' && fecha[2]=='2' && fecha[3]=='4' && fecha[4]=='/'){
					if((fecha[5]=='0' && (fecha[6]>='1' && fecha[6]<='9')) || (fecha[5]=='1' && (fecha[6]>='0' && fecha[6]<='2')) && fecha[7]=='/'){
						if(((fecha[8]>='0' && fecha[8]<='2') && (fecha[9]>='0' && fecha[9]<='9'))|| (fecha[8]=='3' && (fecha[9]=='0' || fecha[9]=='1'))){
							controlfecha=1;
						}
					}
				}
			}
			if(controlfecha==0){
				printf("\nFecha invalida, formato (aaaa/mm/dd)\n");
			}
		}
		mesc[0]=fecha[5];
		mesc[1]=fecha[6];
		diac[0]=fecha[8];
		diac[1]=fecha[9]; 
		mes=atoi(mesc);
		dia=atoi(diac);
			
			pusuario=fopen("usuarios.dat","r+b");
			if(pusuario!=NULL){
		fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);  
		while(!feof(pusuario)){
			if(strcmp(cuilaux,usuarios.cuil)==0){
		        if(monto<=usuarios.saldo){
		        	pago=1;
			        usuarios.saldo=usuarios.saldo-monto;
					fseek(pusuario,sizeof(struct usuarios_str)*(-1),SEEK_CUR);  
					fwrite(&usuarios,sizeof(struct usuarios_str),1,pusuario);
					fseek(pusuario,sizeof(struct usuarios_str),SEEK_END);
					printf("\n---------- PAGO EXITOSO ----------\n");
			        printf("\n---------- VOLVIO A OPERACIONES ----------\n");
					}else{
					printf("\n********* SALDO INSUFICIENTE *********\n");
					printf("\n---------- VOLVIO A OPERACIONES ----------\n");	
				    }
				}
			fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
			}	    
		fclose(pusuario);
	}else{
		printf("\nERROR EN LA APERTURA DEL ARCHIVO DE USUARIOS\n");
	}
	
	if(pago==1){
	    pmovimiento=fopen("movimientos.dat","a+b");
	    if(pmovimiento!=NULL){
	    	movimientos.IIBB=0;
		    movimientos.tipo=3;
            movimientos.monto=monto;
		    movimientos.dia=dia;
			movimientos.mes=mes;
			anio=2024;
			movimientos.anio=anio;
			strcpy(movimientos.cuil_emisor,usuarios.cuil);
			fwrite(&movimientos,sizeof(movimiento_str),1,pmovimiento);
	        fclose(pmovimiento);
	    }else{
		    printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	    }
	
	strcpy(movimtxt,"movimientos_"); //fecha,cuil,monto
	strncat(movimtxt,cuilaux,11);
	strcat(movimtxt,".txt");
	
	pmovtxt=fopen(movimtxt,"ab");
	 if (pmovtxt!=NULL) { 
	   fprintf(pmovtxt,"\n---------------- PAGO EXTERNO ---------------------\n");
	   fprintf(pmovtxt,"Fecha de transferencia: %d/%d/%d\n",anio,mes,dia);
	   fprintf(pmovtxt,"Monto: %.2f\n",monto);
	   fprintf(pmovtxt,"\n-------------------------------------------------------\n");
	   
	   fclose(pmovtxt);
	 }
	else{
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
	}else{
		printf("\n---------- NO SE PUDO CONCRETAR EL PAGO ----------\n");
	}
}

void consultas_usuarios(char cuilaux[]) {
	int controlbucle=0;
	char opcion[5];
	
	while(controlbucle!=1){
		printf("\n1) Saldo actual\n2) Movimientos por fecha\n3) Movimientos por tipo\n4) Movimientos por monto\n5) Transferencias recibidas\n6) Transferencias realizadas\n7) Pagos realizados\n8) Movimientos con retencion de IIBB\n9) Actividad de usuario\n0) Volver a gestion de cuenta");
		printf("\n\nElija una opcion: ");
		fgets(opcion,5,stdin);
		fflush(stdin);
		if (opcion[0]=='1' && opcion[1]=='\n'){ 
			printf("\n---------- SALDO ACTUAL ----------\n");
			saldo_actual(cuilaux);
		}
		if (opcion[0]=='2' && opcion[1]=='\n'){
			printf("\n---------- MOVIMIENTOS POR FECHA ----------\n");
			movimiento_fecha(cuilaux);
	    }
		if (opcion[0]=='3' && opcion[1]=='\n'){
			printf("\n---------- MOVIMIENTOS POR TIPO ----------\n");
			movimiento_tipo(cuilaux);
		}
		if (opcion[0]=='4' && opcion[1]=='\n'){ 
			printf("\n---------- MOVIMIENTOS POR MONTO ----------\n");
			movimiento_monto(cuilaux);
	    }
	    if (opcion[0]=='5' && opcion[1]=='\n'){
	    	printf("\n---------- TRANSFERENCIAS RECIBIDAS ----------\n");
	    	transferencias_recibidas(cuilaux);
	    }
		if (opcion[0]=='6' && opcion[1]=='\n'){ 
			printf("\n---------- TRANSFERENCIAS REALIZADAS ----------\n");
			transferencias_realizadas(cuilaux);
	    }
		if (opcion[0]=='7' && opcion[1]=='\n'){
			printf("\n---------- PAGOS REALIZADOS ----------\n"); 
			pagos_realizados(cuilaux);
	    }
		if (opcion[0]=='8' && opcion[1]=='\n'){ 
			printf("\n---------- MOVIMIENTOS CON RETENCION IIBB ----------\n");
			retencion_iibb(cuilaux);
	    }
	    if (opcion[0]=='9' && opcion[1]=='\n'){
	    	printf("\n---------- MOVIMIENTOS DE USUARIO ----------\n");
			movimiento_usuario(cuilaux);
	    }
		if (opcion[0]=='0' && opcion[1]=='\n'){
			printf("\n---------- VOLVIO A DE GESTION DE CUENTA ----------\n");
			controlbucle=1;
		}
		if ((opcion[0]!='1' && opcion[1]!='\n') || (opcion[0]!='2' && opcion[1]!='\n') || (opcion[0]!='3' && opcion[1]!='\n') || (opcion[0]!='4' && opcion[1]!='\n')|| (opcion[0]!='5' && opcion[1]!='\n')|| (opcion[0]!='6' && opcion[1]!='\n')|| (opcion[0]!='7' && opcion[1]!='\n')|| (opcion[0]!='8' && opcion[1]!='\n')|| (opcion[0]!='9' && opcion[1]!='\n')|| (opcion[0]!='0' && opcion[1]!='\n')){
			printf("\nOpcion incorrecta, intente nuevamente!\n");
		}
	}
}

void saldo_actual(char cuilaux[]) {
	FILE *pusuarios;
	if((pusuarios=fopen("usuarios.dat","rb"))!=NULL){
		fread(&usuarios,sizeof(usuarios_str),1,pusuarios);
		while(!feof(pusuarios)){
			if(strcmp(cuilaux,usuarios.cuil)==0){
				printf("\nSaldo actual: $%.2f\n",usuarios.saldo);	
			}
		    fread(&usuarios,sizeof(usuarios_str),1,pusuarios);
		}
		printf("\n---------- VOLVIO A MENU DE CONSULTAS ----------\n");
		fclose(pusuarios);
	}else{
		printf("\nError al abrir el archivo\n");
	}
}

void movimiento_fecha(char cuilaux[]) {
	FILE *pmovimiento;
	char fecha1[50],fecha2[50],mesc1[3],mesc2[3],diac1[3],diac2[3];
	int controlfecha1=0,controlfecha2=0,anio1,anio2,mes1,mes2,dia1,dia2;
	
	while(controlfecha1==0){
		controlfecha1=0;
		printf("\nFECHA DESDE(aaaa/mm/dd): ");
		fgets(fecha1,50,stdin);
		fflush(stdin);
		if(strlen(fecha1)==11){
			if(fecha1[0]=='2' && fecha1[1]=='0' && fecha1[2]=='2' && fecha1[3]=='4' && fecha1[4]=='/'){
				if((fecha1[5]=='0' && (fecha1[6]>='1' && fecha1[6]<='9')) || (fecha1[5]=='1' && (fecha1[6]>='0' && fecha1[6]<='2')) && fecha1[7]=='/'){
					if(((fecha1[8]>='0' && fecha1[8]<='2') && (fecha1[9]>'0' && fecha1[9]<='9'))|| (fecha1[8]=='3' && (fecha1[9]=='0' || fecha1[9]=='1'))){
						controlfecha1=1;
					}
				}
			}
		}
		if(controlfecha1==0){
			printf("\nFecha invalida, formato (aaaa/mm/dd)\n");
		}
	}
	mesc1[0]=fecha1[5];
	mesc1[1]=fecha1[6];
	diac1[0]=fecha1[8];
	diac1[1]=fecha1[9]; 
	mes1=atoi(mesc1);
	dia1=atoi(diac1); 
		
	while(controlfecha2==0){
		controlfecha2=0;
		printf("\nFECHA HASTA(aaaa/mm/dd): ");
		fgets(fecha2,50,stdin);
		fflush(stdin);
		if(strlen(fecha2)==11){
			if(fecha2[0]=='2' && fecha2[1]=='0' && fecha2[2]=='2' && fecha2[3]=='4' && fecha2[4]=='/'){
				if((fecha2[5]=='0' && (fecha2[6]>='1' && fecha2[6]<='9')) || (fecha2[5]=='1' && (fecha2[6]>='0' && fecha2[6]<='2')) && fecha2[7]=='/'){
					if(((fecha2[8]>='0' && fecha2[8]<='2') && (fecha2[9]>'0' && fecha2[9]<='9')) || (fecha2[8]=='3' && (fecha2[9]=='0' || fecha2[9]=='1'))){
						controlfecha2=1;
					}
				}
			}
		}
		if(controlfecha2==0){
			printf("\nFecha invalida, formato (aaaa/mm/dd)\n");
		}
	}
	mesc2[0]=fecha2[5];
	mesc2[1]=fecha2[6];
	diac2[0]=fecha2[8];
	diac2[1]=fecha2[9]; 
	mes2=atoi(mesc2);
	dia2=atoi(diac2); 
		
	pmovimiento=fopen("movimientos.dat","rb");
	if(pmovimiento!=NULL) {
		fread(&movimientos,sizeof(struct movimiento_str),1,pmovimiento);
		while(!feof(pmovimiento)) {
			if((strcmp(movimientos.cuil_emisor,cuilaux)==0) || (strcmp(movimientos.cuil_receptor,cuilaux)==0)){
				if (movimientos.mes>=mes1 && movimientos.mes<=mes2) { 
					if (movimientos.dia>=dia1 && movimientos.dia<=dia2) { 
						if (movimientos.tipo==1) { 
						    printf("\nTipo de Movimiento: Ingreso");
						    printf("\nMonto: %.2f",movimientos.monto);
						    printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
							printf("\n-----------------------------------------\n");						}
						if (movimientos.tipo==2)  { 
							printf("\nTipo de Movimiento: Transferencia");
							printf("\nTipo de Movimiento: Pago");
							printf("\nMonto: %.2f",movimientos.monto);
							printf("\nIIBB: %.2f",movimientos.IIBB);
							printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
							printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
							printf("\nCuit/Cuil receptor: %s",movimientos.cuil_receptor);
							printf("\n-----------------------------------------\n");						}
						if (movimientos.tipo==3) {
							printf("\nTipo de Movimiento: Pago");
							printf("\nMonto: %.2f",movimientos.monto);
							printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
							printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
							printf("\n-----------------------------------------\n");						}
					}
				}
			}
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimiento);
		}
		printf("\n---------- VOLVIO A CONSULTAS ----------\n");
		fclose(pmovimiento);
	}
    else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
 }
 
void movimiento_tipo(char cuilaux[]) {
	FILE *pmovimientos;
	int controlbucle=0,op;
	char opcion[5];
	
	while(controlbucle!=1){
		printf("\n1) Ingresos\n2) Transferencias\n3) Pagos externos\n4) Volver al menu de consultas\n");
		printf("\nElija una opcion: ");
		fgets(opcion,5,stdin);
		
		if (opcion[0]=='1' && opcion[1]=='\n'){
			printf("\n---------- INGRESOS ----------\n");
		}
		if (opcion[0]=='2' && opcion[1]=='\n'){
			printf("\n---------- TRANSFERENCIAS ----------\n");
		}
		if (opcion[0]=='3' && opcion[1]=='\n'){
			printf("\n---------- PAGOS EXTERNOS ----------\n");
		}
		if(opcion[0]=='4' && opcion[1]=='\n'){
			printf("\n---------- VOLVIO A MENU DE CONSULTAS ----------\n");
			controlbucle=1;
		}
		op = atoi(opcion);
		
		if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
			fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);
			while(!feof(pmovimientos)){
				if(strcmp(cuilaux,movimientos.cuil_emisor)==0){
					if(op==1){
						if(movimientos.tipo==1){
							printf("\nMonto: $%.2f",movimientos.monto);
							printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
							printf("\n");
						}
					}
					if(op==2){
						if(movimientos.tipo==2){
							printf("\nMonto: $%.2f",movimientos.monto);
						    printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
						    printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
						    printf("Cuit/Cuil receptor: %s",movimientos.cuil_receptor);
						    printf("\n");
						}
					}
					if(op==3) {
						if(movimientos.tipo==3){
							printf("\nMonto: $%.2f",movimientos.monto);
							printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
							printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
							printf("\n");
						}
					}	
				}
				fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);	
			}
			printf("\n\n---------- VOLVIO A MOVIMIENTOS POR TIPO ----------\n");
			fclose(pmovimientos);		
		}else {
			printf("\nError al abrir el archivo");
		}	
	}
}

void movimiento_monto(char cuilaux[]) {
	FILE *pmovimientos;
	int controlbucle=0,op,controlopcion;
	char opcion[5];
	float monto;
	
	while(controlbucle!=1){ 
	    controlopcion=0;
	    while(controlopcion==0) { 
	      controlopcion=0;
	      printf("\n1) Buscar movimientos mayores a...\n2) Buscar movimientos menores a...\n3) Volver a consultas\n");
		  printf("\nElija una opcion: ");
		  fgets(opcion,5,stdin);
		  fflush(stdin);
			
		if (opcion[0]=='1' && opcion[1]=='\n') {
			printf("\n---------- MOVIMIENTOS MAYORES A ----------\n");
			monto=control_monto();
			controlopcion=1;
		}
		if (opcion[0]=='2' && opcion[1]=='\n'){
			printf("\n---------- MOVIMIENTOS MENORES A ----------\n");
			monto=control_monto();
			controlopcion=1;
		}
		if (opcion[0]=='3' && opcion[1]=='\n'){
			controlbucle=1;
			controlopcion=1;
		}
		 
		 if (opcion[0]!='1' && opcion[1]!='\n' || opcion[0]!='2' && opcion[1]!='\n' || opcion[0]!='3' && opcion[1]!='\n') { 
		   printf("\nopcion erronea\n");
		 }
		 
	   }
			
		
		op=atoi(opcion);
				
		if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){	
			fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);
			while(!feof(pmovimientos)){
				if(strcmp(cuilaux,movimientos.cuil_emisor)==0){
					if(op==1){
						if(movimientos.monto>=monto) {
							if(movimientos.tipo==1){
								printf("\nTipo de movimiento: Ingreso de dinero");
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\n");
							}
							if(movimientos.tipo==2){
								printf("\nTipo de movimiento: Transferencia");
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
				        		printf("\nCuit/Cuil receptor: %s",movimientos.cuil_receptor);
				        		printf("\n");
							}
							if(movimientos.tipo==3){
								printf("\nTipo de movimiento: Pago a externo");
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
								printf("\n");
							}
				        }
					}
					if(op==2){
						if(movimientos.monto<=monto) {
							if(movimientos.tipo==1){
								printf("\nTipo de movimiento: Ingreso de dinero");
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\n");
							}
							if(movimientos.tipo==2){
								printf("\nTipo de movimiento: Transferencia");
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
				        		printf("Cuit/Cuil receptor: %s",movimientos.cuil_receptor);
				        		printf("\n");
							}
							if(movimientos.tipo==3){
								printf("\nTipo de movimiento: Pago a externo");
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("Cuit/Cuil emisor: %s",movimientos.cuil_emisor);
								printf("\n");
							}
				        }
					}
			    }
			    fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);
			}
			
			printf("\n---------- VOLVIO A CONSULTAS ----------\n");
			fclose(pmovimientos);
		}
		else{
			printf("\nError al abrir el archivo\n");
		}			 
	}
}

void transferencias_recibidas(char cuilaux[]) {
	FILE *pmovimientos;

 	if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
 	    fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
 		while(!feof(pmovimientos)){
 			if(movimientos.tipo==2 && strcmp(cuilaux,movimientos.cuil_receptor)==0){ 
 				printf("\nMonto: $%.2f",movimientos.monto);
	            printf("\nFecha: 2024/%d/%d",movimientos.mes,movimientos.dia);
	            printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
	            printf("\n");
			 }
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos); 
		 }
		printf("\n---------- VOLVIO A CONSULTAS ----------\n");
		 fclose(pmovimientos);
	 }else{
	 	printf("\nError al abrir el archivo\n");
	 }
}

void transferencias_realizadas(char cuilaux[]){
 	FILE *pmovimientos;

 	if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
 	    fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
 		while(!feof(pmovimientos)){
 			if(movimientos.tipo==2 && strcmp(cuilaux,movimientos.cuil_emisor)==0){ 
 				printf("\nMonto: $%.2f",movimientos.monto);
	            printf("\nFecha: 2024/%d/%d",movimientos.mes,movimientos.dia);
	            printf("\nCuit/Cuil receptor: %s",movimientos.cuil_receptor);
	            printf("\n");
			 }
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos); 
		 }
		 printf("\n---------- VOLVIO A CONSULTAS ----------\n");
		 fclose(pmovimientos);
	 }else{
	 	printf("\nError al abrir el archivo\n");
	 }
}

void pagos_realizados(char cuilaux[]){
 	FILE *pmovimientos;

 	if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
 	    fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
 		while(!feof(pmovimientos)){
 			if(movimientos.tipo==3 && strcmp(cuilaux,movimientos.cuil_emisor)==0){ 
 				printf("\nMonto: %.2f",movimientos.monto);
	            printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
	            printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
	            printf("\n");
			 }
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos); 
		 }
		 printf("\n---------- VOLVIO A CONSULTAS ----------\n");
		 fclose(pmovimientos);
	 }else{
	 	printf("\nError al abrir el archivo\n");
	 }
}

void retencion_iibb(char cuilaux[]) {
	FILE *pmovimientos;

 	if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
 	    fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
 		while(!feof(pmovimientos)){
 			if(movimientos.IIBB!=0 && (strcmp(cuilaux,movimientos.cuil_receptor)==0 || strcmp(cuilaux,movimientos.cuil_emisor)==0)){ 
 				printf("\nMonto: $%.2f",movimientos.monto);
 				printf("\nIIBB: $%.2f",movimientos.IIBB);
	            printf("\nFecha: 2024/%d/%d",movimientos.mes,movimientos.dia);
	            if(movimientos.tipo==1){
	            	printf("\nUsted es IVA sujeto exento");
				}
				if(movimientos.tipo==2){
	            	printf("\nUsted es responsable inscripto");
				}
				if(movimientos.tipo==7){
	            	printf("\nUsted es monotributista");
				}
	            printf("\n");
			 }
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos); 
		 }
		printf("\n---------- VOLVIO A CONSULTAS ----------\n");
		 fclose(pmovimientos);
	 }else{
	 	printf("error al abrir el archivo");
	 }
}

void movimiento_usuario(char cuilaux[]) { 
	FILE *pmovimientos;
	int cmov=0;
	float totalingreso=0,totalrecibido=0,totalenviado=0,totalpagado=0;
	
	
	pmovimientos=fopen("movimientos.dat","rb");  
	if (pmovimientos!=NULL) { 
	
		fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
		while(!feof(pmovimientos)) { 
			if(strcmp(movimientos.cuil_emisor,cuilaux)==0){
				if(movimientos.tipo==1){
					printf("Tipo de movimiento: Ingreso");
					printf("\nMonto: $%.2f",movimientos.monto);
					printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
					printf("\n-----------------------------------------\n");
					cmov++;
					totalingreso=totalingreso+movimientos.monto;
				}
				
				if(movimientos.tipo==2) {
					printf("Tipo de movimiento: Transferencia Enviada");
					printf("\nMonto: $%.2f",movimientos.monto);
					printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
					printf("\nCUIT/CUIL receptor: %s",movimientos.cuil_receptor);
					printf("\n-----------------------------------------\n");
					cmov++;
					totalenviado=totalenviado+movimientos.monto;
				}
				if(movimientos.tipo==3){
					printf("Tipo de movimiento: Pago");
					printf("\nMonto: $%.2f",movimientos.monto);
					printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
					printf("\n-----------------------------------------\n");
					cmov++;
					totalpagado=totalpagado+movimientos.monto;	
    			}
				}
    		if (strcmp(movimientos.cuil_receptor,cuilaux)==0){
    			if(movimientos.tipo==2){
    				printf("Tipo de movimiento: Transferencia Recibida");
					printf("\nMonto: $%.2f",movimientos.monto);
					printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
					printf("\nCUIT/CUIL Emisor: %s",movimientos.cuil_emisor);
					printf("\n-----------------------------------------\n");
					cmov++;
					totalrecibido=totalrecibido+movimientos.monto;
				}
			}
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
		}
		fclose(pmovimientos);
}else{
	printf("error al abrir el archivo");
	}
	printf("\n---------- RESUMEN DE USUARIO ----------\n");
	printf("\n- Total de movimientos: %d\n",cmov);
	printf("\n- Total de dinero ingresado: $%.2f\n",totalingreso);
	printf("\n- Total de dinero enviado en transferencias: $%.2f\n",totalenviado);
	printf("\n- Total de dinero recibido en transferencias: $%.2f\n",totalrecibido);
	printf("\n- Total de dinero pagado a externos: $%.2f\n",totalpagado);
	printf("\n---------- VOLVIO A CONSULTAS ----------\n");
}
	
void consultas_generales(){
	char opcion[5];
	int controlbucle=0;
    
	while(controlbucle!=1){ 
	controlbucle=0;
	printf("\n1) Movimientos por tipo\n2) Movimientos por monto\n3) Pagos realizados\n4) Movimientos con retencion de IIBB\n5) Umbral especifico\n0) Volver a gestion de cuenta");
	printf("\n\nElija una opcion: ");
	fgets(opcion,5,stdin);
	fflush(stdin);
	if (opcion[0]=='1' && opcion[1]=='\n'){ 
	    printf("\n---------- MOVIMIENTOS POR TIPO ----------\n");
		movimiento_tipo1();
		}
		if (opcion[0]=='2' && opcion[1]=='\n'){
		    printf("\n---------- MOVIMIENTOS POR MONTO ----------\n");
			movimiento_monto1();
	    }
		if (opcion[0]=='3' && opcion[1]=='\n'){
			printf("\n---------- PAGOS REALIZADOS ----------\n");
			pagos_realizados1();
		}
		if (opcion[0]=='4' && opcion[1]=='\n'){ 
			printf("\n---------- MOVIMIENTOS CON RETENCION IIBB ----------\n");
			retencion_iibb1();
	    }
	    if (opcion[0]=='5' && opcion[1]=='\n'){
	    			printf("\n----------\nUSUARIOS POR DEBAJO DE UN MONTO ESPECIFICO\n----------\n");
	    	umbral_especifico();
	    }
		if (opcion[0]=='0' && opcion[1]=='\n'){
			printf("\n---------- VOLVIO A DE GESTION DE CUENTA ----------\n");
			controlbucle=1;
		}
		if ((opcion[0]!='1' && opcion[1]!='\n') || (opcion[0]!='2' && opcion[1]!='\n') || (opcion[0]!='3' && opcion[1]!='\n') || (opcion[0]!='4' && opcion[1]!='\n')|| (opcion[0]!='5' && opcion[1]!='\n') || (opcion[0]!='0' && opcion[1]!='\n')){
			printf("\nOpcion incorrecta, intente nuevamente!\n");
		}
	}
}
 
void movimiento_tipo1() {
	FILE *pmovimientos;
	int controlbucle=0,op,controlopcion;
	char opcion[5];
	
	while(controlbucle==0){ 
	    controlopcion=0;
		
		while (controlopcion==0) { 
		controlopcion=0;
		printf("\n1) Ingresos\n2) Transferencias\n3) Pagos externos\n4) Volver al menu de consultas\n");
		printf("\nElija una opcion: ");
		fgets(opcion,5,stdin);
		fflush(stdin);
		if (opcion[0]=='1' && opcion[1]=='\n'){
			printf("\n---------- INGRESOS ----------\n");
			controlopcion=1;
		}
		if (opcion[0]=='2' && opcion[1]=='\n'){
			printf("\n---------- TRANSFERENCIAS ----------\n");
			controlopcion=1;
		}
		if (opcion[0]=='3' && opcion[1]=='\n'){
			printf("\n---------- PAGOS EXTERNOS ----------\n");
			controlopcion=1;
		}
		if(opcion[0]=='4' && opcion[1]=='\n'){
			printf("\n---------- VOLVIO A MENU DE CONSULTAS ----------\n");
			controlbucle=1;
			controlopcion=1;
		} 
		 
		 if (opcion[0]!='1' && opcion[1]!='\n' || opcion[0]!='2' && opcion[1]!='\n' || opcion[0]!='3' && opcion[1]!='\n' || opcion[0]!='4' && opcion[1]!='\n') { 
		   printf("\nopcion erronea\n");
		   controlopcion=0;
		 }
		 
	  }
		
		op = atoi(opcion);
		
		if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
			fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);
			while(!feof(pmovimientos)){
					if(op==1){
						if(movimientos.tipo==1){
							printf("\nMonto: $%.2f",movimientos.monto);
							printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
							printf("\n");
						}
					}
					if(op==2){
						if(movimientos.tipo==2){
							printf("\nMonto: $%.2f",movimientos.monto);
						    printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
						    printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
						    printf("Cuit/Cuil receptor: %s",movimientos.cuil_receptor);
						    printf("\n");
						}
					}
					if(op==3) {
						if(movimientos.tipo==3){
							printf("\nMonto: $%.2f",movimientos.monto);
							printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
							printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
							printf("\n");
						}
					}	
				fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);	
		    }
			printf("\n\n---------- VOLVIO A MOVIMIENTOS POR TIPO ----------\n");
			fclose(pmovimientos);
		}else {
			printf("\nError al abrir el archivo");
		}
	}
}

void movimiento_monto1() {
	FILE *pmovimientos;
	int controlbucle=0,op;
	char opcion[5];
	float monto;
	
	while(controlbucle!=1){
		printf("\n1) Buscar movimientos mayores a...\n2) Buscar movimientos menores a...\n3) Volver a consultas\n");
		printf("\nElija una opcion: ");
		gets(opcion);
			
		if (opcion[0]=='1' && opcion[1]=='\0') {
			printf("\n---------- MOVIMIENTOS MAYORES A ----------\n");
			monto=control_monto();
		}
		if (opcion[0]=='2' && opcion[1]=='\0'){
			printf("\n---------- MOVIMIENTOS MENORES A ----------\n");
			monto=control_monto();
		}
		if (opcion[0]=='3' && opcion[1]=='\0'){
			controlbucle=1;
		}	
		
		op=atoi(opcion);
				
		if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){	
			fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);
			while(!feof(pmovimientos)){
					if(op==1){
						if(movimientos.monto>=monto) {
							if(movimientos.tipo==1){
								printf("\nTipo de movimiento: Ingreso de dinero");
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\n");
							}
							if(movimientos.tipo==2){
								printf("\nTipo de movimiento: Transferencia");
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
				        		printf("\nCuit/Cuil receptor: %s",movimientos.cuil_receptor);
				        		printf("\n");
							}
							if(movimientos.tipo==3){
								printf("\nTipo de movimiento: Pago a externo");
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
								printf("\n");
							}
				        }
					}
					if(op==2){
						if(movimientos.monto<=monto) {
							if(movimientos.tipo==1){
								printf("\nTipo de movimiento: Ingreso de dinero");
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\n");
							}
							if(movimientos.tipo==2){
								printf("\nTipo de movimiento: Transferencia");
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
				        		printf("\nCuit/Cuil receptor: %s",movimientos.cuil_receptor);
				        		printf("\n");
							}
							if(movimientos.tipo==3){
								printf("\nTipo de movimiento: Pago a externo");
								printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
								printf("\nMonto: $%.2f",movimientos.monto);
								printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
								printf("\n");
							}
				        }
					}
			    fread(&movimientos,sizeof(movimiento_str),1,pmovimientos);
			}
			
			printf("\n---------- VOLVIO A CONSULTAS ----------\n");
			fclose(pmovimientos);
		}
		else{
			printf("\nError al abrir el archivo\n");
		}			 
	}
}

void pagos_realizados1(){
 	FILE *pmovimientos;

 	if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
 	    fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
 		while(!feof(pmovimientos)){
 			if(movimientos.tipo==3){ 
 				printf("\nMonto: %.2f",movimientos.monto);
	            printf("\nFecha: %d/%d/%d",movimientos.anio,movimientos.mes,movimientos.dia);
	            printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
	            printf("\n");
			 }
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos); 
		 }
		 printf("\n---------- VOLVIO A CONSULTAS ----------\n");
		 fclose(pmovimientos);
	 }else{
	 	printf("\nError al abrir el archivo\n");
	 }
}

void retencion_iibb1() {
	FILE *pmovimientos;

 	if((pmovimientos=fopen("movimientos.dat","rb"))!=NULL){
 	    fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos);
 		while(!feof(pmovimientos)){
 			if(movimientos.IIBB!=0){ 
 				printf("\nMonto: $%.2f",movimientos.monto);
 				printf("\nIIBB: $%.2f",movimientos.IIBB);
	            printf("\nFecha: 2024/%d/%d",movimientos.mes,movimientos.dia);
	            printf("\nCuit/Cuil emisor: %s",movimientos.cuil_emisor);
	            printf("\n");
			 }
			fread(&movimientos,sizeof(struct movimiento_str),1,pmovimientos); 
		 }
		printf("\n---------- VOLVIO A CONSULTAS ----------\n");
		 fclose(pmovimientos);
	 }else{
	 	printf("error al abrir el archivo");
	 }
}

void umbral_especifico() {
	FILE *pusuarios;
	char op[5];
	int controlbucle=0,umbral,controlumbral=0;
	float monto=0;
	
	    monto=control_monto();
	    pusuarios = fopen("usuarios.dat","rb");
	    if(pusuarios!=NULL){
		    fread(&usuarios,sizeof(usuarios_str),1,pusuarios);
		    while(!feof(pusuarios)){
			    if(usuarios.saldo<=monto){
				printf("\n");
				printf("Cuil/cuit: %s",usuarios.cuil);
				printf("Nombre y apellido: %s",usuarios.nombre_completo);
				printf("Saldo: $%.2f",usuarios.saldo);
				printf("\nAlias: %s",usuarios.alias);
				printf("\n-----------------------------------------\n");
			}
			fread(&usuarios,sizeof(usuarios_str),1,pusuarios);
		}
	printf("\n---------- VOLVIO AL MENU PRINCIPAL ----------\n");
	fclose(pusuarios);
	}else{
		printf("error al abrir el archivo");
	}		
}

void cuenta_banco() {
	FILE *pbanco,*pusuario;
	char cuil[50],tipocadena[5],opcioncadena[5];
	int control=0,encontrocuenta,ncuentaux=0,i,bandera,tipo=0,opcion=0,existeusuario;
	
	while(control==0) {
		encontrocuenta=0;
		opcion=0;
		bandera=1;
		tipo=0;
		existeusuario=0;

			printf("\n----------------------\n\tREGISTRAR CUENTA DE BANCO\n----------------------\n");
			printf("\n- CUIL/CUIT: ");
			fgets(cuil,50,stdin);
			fflush(stdin);
			while(bandera==1) {
				bandera=0;
				i=0;
				while(i<=49 && bandera!=1 && cuil[i]!='\n') {
					if(cuil[i]!='0' && cuil[i]!='1' && cuil[i]!='2' && cuil[i]!='3' && cuil[i]!='4' && cuil[i]!='5' && cuil[i]!='6' && cuil[i]!='7' && cuil[i]!='8' && cuil[i]!='9') {
						bandera=1;
					}
					i++;
				}
				if(i!=11) {
					bandera=1;
				}
				if(bandera==1) {
					printf("\nDato invalido!\n . Unicamente numeros, sin separacion entre los digitos.\n . 11 digitos\n");
					printf("\n- CUIL/CUIT: ");
					fgets(cuil,50,stdin);
			        fflush(stdin);
				}
			} 
			 
			 pusuario = fopen ("usuarios.dat", "rb"); //abre el archivo de tipo lectura
	         if(pusuario != NULL) { 
	          fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);  
              while(!feof(pusuario)) { 
                if (strcmp(cuil,usuarios.cuil)==0) {
                  existeusuario=1;
				}
                fread(&usuarios,sizeof(struct usuarios_str),1,pusuario);
			  }
	           
	           fclose(pusuario);
			 } 
			  else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
			} 
			
		  if (existeusuario==1) { 
		    while(tipo!=1 && tipo!=2) {
				printf("\n1) Caja de Ahorro\n2) Cuenta Corriente\n");
				printf("\nElija el tipo: ");
				fgets(tipocadena,5,stdin);
				fflush(stdin);
				if(tipocadena[0]=='1' && tipocadena[1]=='\n') {
					tipo=1;
				}
				if(tipocadena[0]=='2' && tipocadena[1]=='\n') {
					tipo=2;
				}
				if((tipocadena[0]!='1' && tipocadena[1]!='\n') || (tipocadena[0]!='2' && tipocadena[1]!='\n')) {
					printf("\nOpcion incorrecta, intente nuevamente!\n");
				}
			}
			pbanco=fopen("cuenta_bancos.dat","ab");
		    pbanco=fopen("cuenta_bancos.dat","rb");
		    if(pbanco!=NULL) {
			fread(&cuentabanco,sizeof(struct cuentabanco_str),1,pbanco);
			  while(!feof(pbanco)) {
				if(strcmp(cuentabanco.cuil,cuil)==0 && tipo==cuentabanco.tipo) {
					encontrocuenta=1;
					fseek(pbanco,sizeof(struct cuentabanco_str),SEEK_END);
				}
				fread(&cuentabanco,sizeof(struct cuentabanco_str),1,pbanco);
			}
			fclose(pbanco);
	      }
		else {
			printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
		}
		if(encontrocuenta==1) {
			printf("\n********* Cuenta existente *********\n");
		}
		if(encontrocuenta==0) {
			ncuentaux=incremento_ncuentacbu()+1;
			pbanco=fopen("cuenta_bancos.dat","ab");
			if(pbanco!=NULL) {
				cuentabanco.tipo=tipo;
				strcpy(cuentabanco.cuil,cuil);
				cuentabanco.cbu.nentidad=285;
				cuentabanco.cbu.nsucursal=5900;
				cuentabanco.cbu.dv1=7;
				cuentabanco.cbu.ncuenta=ncuentaux;
				cuentabanco.cbu.dv2=3;
				
				fwrite(&cuentabanco,sizeof(struct cuentabanco_str),1,pbanco);
				printf("\n-------- Registo exitoso --------\n");
				fclose(pbanco);
			}
			else {
				printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
			}
		} 
	  } 
	   else { 
	     printf("\nNo es posible crear la cuenta de banco\n");
	   }	
			
		

		while(opcion!=1 && opcion!=2) {
			printf("\n1) Continuar en registro cuenta de banco\n2) Volver al menu principal\n");
			printf("\nElija una opcion: ");
			fgets(opcioncadena,5,stdin);
			fflush(stdin);
			if(opcioncadena[0]=='1' && opcioncadena[1]=='\n') {
				opcion=1;
			}
			if(opcioncadena[0]=='2' && opcioncadena[1]=='\n') {
				printf("\n---------- VOLVIO AL MENU PRINCIPAL ----------\n");
				opcion=2;
			}
			if((opcioncadena[0]!='1' && opcioncadena[1]!='\n') || (opcioncadena[0]!='2' && opcioncadena[1]!='\n')) {
				printf("\nOpcion incorrecta, intente nuevamente!\n");
			}
		}
		if(opcion==2) {
			control=1;
		}
   	  	
     }
  }

int incremento_ncuentacbu() {
	FILE *pbanco;
	int ncuenta=0;
	
	pbanco=fopen("cuenta_bancos.dat","rb");
	if(pbanco!=NULL) {
		fseek(pbanco,sizeof(struct cuentabanco_str)*(-1),SEEK_END);
        fread(&cuentabanco,sizeof(struct cuentabanco_str),1,pbanco);
        ncuenta=cuentabanco.cbu.ncuenta;
		fclose(pbanco);
	}
	else {
		printf("\nERROR EN LA APERTURA DEL ARCHIVO\n");
	}
return (ncuenta);
} 
