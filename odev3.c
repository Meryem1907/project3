#include <stdio.h>
#include <stdlib.h>
//Temel durum limitini tanýmlayalým
#define MAX_DURUM 100

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int main(int argc, char *argv[]) {
	// 1.Durum yönetimi (int deðiþkenleri)
	int saglik=100;
	int enerji=100;
	int yemek=10;
	char komut;
	int i;
	
	//F komutu için gerekli deðiþkenler
	int sifre = 1234;
	int kullanici_sifre;
	
	printf("---Hayatta Kalma Simulatoru---\n");
	printf("Komutlar: S,A,E,R,P(Tehlike),F(Sifreli ilerleme),X(Cikis)\n");
	
	//2. Ana Oyun Döngüsü (DO-WHILE)
	//Oyun, 'X' girilene veya saglik/enerji bitene kadar devam eder.
	
	do
	{
		//Mevcut durumu göster
		printf("\n| DURUM: Saglik: %d, Enerji: %d, Yemek: %d |\n", saglik, enerji, yemek);
		printf("Komutunuzu Giriniz: ");
		scanf(" %c", &komut);
		
		printf("--------------------------\n");
		
		//3.Komut Ýþleme (SWITCH-CASE)
		switch (komut)
		{
			case 'A': // Avlanma
			printf("Avlanma denemesi...\n");
			enerji-=10;
			// Avlanma sonucunda ihtimali deðerlendirme (IF-ELSE ile sabit bir mantýk kuruyoruz)
			
			if(enerji>40)
			{
				// Enerji yuksekse baþarý ihtimali yüksek olsun (Mantýksal ihtimal)
				printf("Basarili! 1 adet yemek buldunuz.\n");
				yemek+=1;
			} 
			else
			{
				printf("Enerjiniz dusuktu, basarisiz oldunuz.\n");
				saglik-=3;
			}
			break;
			case 'S': // Sýðýnak Kurma 
			printf("Siginak kuruluyor...\n");
			
			// Yemek kullanma ve durum kontrolü (IF-ELSE)
			if(enerji >=60 && yemek>0)
			{
				printf("Iyi bir siginak buldunuz. Yemek tuketildi. Saglik ve enerji yukseldi.\n");
				yemek-=1;
				saglik+=20;
				enerji+=25;
				
			}
			else if(enerji >=50 || saglik >45)
			{
				printf("Zyif bir siginak buldunuz. Sadece dinlenildi.\n");
				enerji+=5;
			}else 
			{
				printf("Siginak bulmak icin cok zayifsiniz. Enerji kaybi.\n");
				enerji-=5;
			}
			break;
			
			case 'E'://Envanteri Görüntüle (Yeni komut)
			printf("Envanteriniz: \n");
			printf("-Yemek sayisi: %d\n", yemek);
			printf("-Mevcut enerji: %d\n", enerji);
			break;
			
			case 'R': //Dinlenme
			printf("Kisa bir mola veriyorsunuz.\n");
			enerji+=15;
			//Saðlýk kontrolü (eðer çok düþmüþse iyileþme)
			if(saglik <40)
			{
				printf("Sagliginiz biraz iyilesti.\n");
				saglik +=10;
			}
			break;
			
			case 'P': // Bölgedeki Tehlike Serisini Simüle Et
			printf("Tehlike Simulasyonu---\n");
			
			for (i=0; i<3; i++)
			{
				if(i==0)
				{
					printf("-Hava sartlari enerjinizi azaltti.\n");
					enerji -=10;
				}else if(i==1)
				{
					printf("-Bir yirtici gordunuz. Kacis icin enerji harcandi.\n");
					enerji -=15;
				}else 
				{
					printf("-Hafif yaralandiniz.\n");
					saglik -=5;
				}
			}
			break;
			
			case 'F': //Þifreli Ýlerleme
			printf("Sifreli engeli asmak icin ilerliyorsunuz...\n");
			
			do{
				printf("Engeli asmak icin 4 haneli sifreyi giriniz (cikis icin 0): ");
				scanf(" %d", &kullanici_sifre);
				if(kullanici_sifre ==0)
				{
					printf("Vazgecildi. Geri donuldu.\n");
					break;
				}
				if(kullanici_sifre ==sifre)
				{
					printf("Sifre dogru! Enerji harcayarak ilerlediniz.\n");
					enerji -=10;
					break;
				}else
				{
					printf("Yanlis sifre! Tekrar deneyin.\n");
				}
			}while (1); //Sonsuz döngü , doðru þifre veya 0 girilince break ile kýrýlýr.
			break;
			
			case 'X': // Çýkýþ 
			printf("Simulasyon sonlandiriliyor...\n");
			break;
			
			default: printf("Gecersiz komut.\n");
			break;
		}
		
		//Saðlýk /Enerji Sýnýr Kontrolü
		if(enerji > MAX_DURUM) saglik= MAX_DURUM;
		if(enerji > MAX_DURUM) enerji= MAX_DURUM;
		if(saglik < 0) saglik= 0;
		if(enerji < 0) enerji= 0;
		
		//Her turda enerji/saðlýk doðal düþüþü
		enerji -=1;
	
		//5.DO-WHILE Koþulu (Oyun bitiþ kontrolü)
		}while(komut != 'X' && saglik > 0 && enerji > 0);
		
		//Oyun sonu raporu
		printf("\n---SIMULASYON SONA ERDI---\n");
		if(saglik<=0 || enerji<=0)
		{
			printf("Maalesef hayatta kalmayi basaramadiniz.\n");
		}else
		{
			printf("Basariyla cikis yaptiniz. Kalan yemek: %d\n", yemek);
		}
	
	
	return 0;
}
