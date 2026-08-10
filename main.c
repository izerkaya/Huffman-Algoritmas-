#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//21100011055 - Ilker Zekeriya Erkaya - Huffman Algoritmasi 

typedef struct h
{
	char harf;
	int harf_adet;
	struct h *next;
}Harfler;

typedef struct t
{
	char harf;
	char temsil_bit[5];
	struct t *next;
}Temsil;

typedef struct n
{
	int agirlik;
	char sol_cocuk; //Sol cocuk dal degil ise bir node ise 
	char sag_cocuk;	//Sag cocuk dal degilse bir node ise 
	int kontrol_sol; //Eger sol cocuk node ise degeri 1 , dal ise 0 
	int kontrol_sag; //Eger sag cocuk node ise degeri 1 ,dal ise 0
	struct n *right; //Sag cocuk bir dal ise 
	struct n *left; //Sol cocuk bir dal ise 
}node;

typedef struct A
{
	node *dal; //Dallari Tutan Agac Yapisi
	struct A *next; //Siradaki Dallari Tutuyor. En sonunda dallari birlestirerek tek bir agac yapiyoruz.
}Agac;

Harfler *Node_Sirala(Harfler *harfler,int *kontrol); // Gorevi --> Frekanslari Hesaplanan Nodelari Siralamak
void Harflerin_Temsili(node *agac,char temsil_bit[],int i); //Gorevi --> Harflerin Bitlerini Ayarlamak
void pre_order(node *agac,FILE *filepointer,FILE *filepointer_agac); // Gorevi --> Agactaki Harfleri Preorder Olarak Basiyor.

Temsil *temsil = NULL;
Temsil *iter_temsil;

int main(int argc, char *argv[]) 
{
	char cumle[200];
	int i=0;
	Agac *agac = NULL;
	node *root = NULL;
	Agac *iter_agac;
	char karakter;
	int kontrol=0;
	Harfler *harfler_iter;
	Harfler *harfler = NULL;
	
	//Dosyadan Cumleyi Okuma Islemi
	FILE *filepointer = fopen("Cumle.txt","r");
	if (filepointer == NULL)
	{
		printf("\n\nDosya Yolu Bulunamadi ...\n\n");
		exit(0);	
	}
	
	while (!feof(filepointer))
	{
		karakter = fgetc(filepointer); //Dosyadan Surekli Olarak Bir Karakter Aliniyor
		cumle[i++] = karakter;
		harfler_iter = harfler; //Iter en basa getiriliyor.
		
		if (harfler == NULL) //Eger daha onceden hic karakter eklenmediyse struct yapimiza karakter ekleniyor.
		{
			harfler = (Harfler *)calloc(1,sizeof(Harfler)); 
			harfler->harf = karakter;
			harfler->harf_adet = 1;
			harfler->next = NULL;
		}
		
		if (karakter == -1) //Eger en son karaktere geldiyse (-1 e denk geliyor ) while dongusundan cikiliyor.
			break;
		
		while (harfler_iter!=NULL)  //Burada struct yapisi icinde harfin varligini kontrol ediyor. Eger harf var ise harf adedi 1 arttiliyor yoksa ise yeni node olusturuluyor.
		{
			if (harfler_iter->harf == karakter)
			{
				harfler_iter->harf_adet+=1;
				break;
			}
			
			if (harfler_iter->next==NULL)
			{
				Harfler *temp = (Harfler *)calloc(1,sizeof(Harfler));
				temp->harf = karakter;
				temp->harf_adet = 1;
				temp->next=NULL;
				harfler_iter->next = temp;
				break;
			}			
			harfler_iter = harfler_iter->next;						
		}
	}		
	//Struct yapisindaki nodelari siralama islemi yapiyoruz.	
	while (kontrol!=1)
	{
		harfler = Node_Sirala(harfler,&kontrol);	
	}
	kontrol=0;		
	harfler_iter = harfler;	
	
	printf("TXT Dosyasindan Alinan Cumle : %s\n\nHarfler ve Frekanslari :\n",cumle);
	while (harfler_iter!=NULL)
	{
		printf("	Karakter : %c --> Adet : %d \n",harfler_iter->harf,harfler_iter->harf_adet);
		harfler_iter = harfler_iter->next;
	}
	
	printf("\n\n");
	
	while (1==1)
	{
		Harfler *temp1 = harfler; //Sirasiyla ilk harf ve tekrar adedi farkli bir dugume kaydediliyor.
		Harfler *temp2=NULL;
		if (harfler->next!=NULL) //Ikinci harf var ise dugumlerden kaldirilmadiysa 
			temp2 = harfler->next; //Temp2 ye kaydediliyor
		
		if (agac == NULL) //Eger agaca daha onceden hic veri eklenmediyyse
		{
			agac = (Agac *)calloc(1,sizeof(Agac)); //Agac olusturuluyor
			agac->dal = (node *)calloc(1,sizeof(node)); //agacin dali olusturuluyor ve deger atamalari yapiliyor
			agac->dal->left = NULL; //Elimizde bir pointer verisi olmadigi icin iki kisimda NULL yapiliyor
			agac->dal->right = NULL;			
			agac->dal->agirlik = temp1->harf_adet + temp2->harf_adet; // agacin dali 2 harfin frekans toplami oluyor
			agac->dal->sol_cocuk = temp1->harf; // agacin sol cocugu , ilk harfin ASCII tablosundaki degeri olarak tutuluyor
			agac->dal->kontrol_sol = 1; //Bir harf atamasi yapildigi icin icindeki sol cocuk kontrol 1 yapiliyor
			agac->dal->sag_cocuk = temp2->harf; //agacin sag cocugu , ikinci harfin ASCII tablosundaki degeri olarak tutuluyor
			agac->dal->kontrol_sag = 1; //Bir harf atamasi yapildigi icin icindeki sag cocuk kontrol 1 yapiliyor
			agac->next = NULL;		
			iter_agac = agac;	//iter bir kaydiriliyor		
			
			harfler = temp2->next; //Harflerin yeni baslangic adresi alinmayan veriye dogru kaydiriliyor.
			free(temp1); //Ilk harf sistemden siliniyor
			free(temp2);  //Ikinci harf sistemden siliniyor
		}
		else //Eger agac bos degil doluysa 
		{
			if (temp2 == NULL) // Ikinci bir harf var mi diye kontrol ediliyor eger yoksa ilk harf ile islem yapilip donguden cikiliyor
			{
				kontrol=1;
				goto jump;
				geri_donus:
				break;
			}
			//Eger 1. harfin frekansi ve 2. harfin frekansi olusan ilk agacimizin agirligindan dusukse yeni bir agac olusturuluyor.
			if (temp1->harf_adet <= agac->dal->agirlik && temp2->harf_adet <= agac->dal->agirlik)
			{
				Agac *temp = (Agac *)calloc(1,sizeof(Agac));
				temp->dal = (node *)calloc(1,sizeof(node));
				temp->dal->left = NULL;
				temp->dal->right = NULL;			
				temp->dal->agirlik = temp1->harf_adet + temp2->harf_adet;
				temp->dal->sol_cocuk = temp1->harf;
				temp->dal->kontrol_sol = 1;
				temp->dal->sag_cocuk = temp2->harf;
				temp->dal->kontrol_sag = 1;
				temp->next = NULL;
				iter_agac->next = temp;
				iter_agac= iter_agac->next;
				
				harfler = temp2->next; //Harflerin baslangici yenide daha onceden ele alinmamis bir dugum oluyor ve ilk ve ikinci harf bellekten siliniyor.
				free(temp1);
				free(temp2);
	 
			}
			//Eger 1. harf agac dalindan kucukse ve 2. harf agac dalindan buyukse VEYA 1.harfin frekansi agacin dalindan buyukse 1. dala gore islem yapiliyor
			else if ( ((temp1->harf_adet <= agac->dal->agirlik) && (temp2->harf_adet > agac->dal->agirlik)) || (agac->dal->agirlik < temp1->harf_adet))
			{
				jump: // yukardaki temp2==NULL kontrolu buraya gonderiyor
				fflush(stdin);
				Agac *temp = (Agac *)calloc(1,sizeof(Agac)); //yeniden bir tutucu agac olusturuluyor
				
				temp->dal = (node *)calloc(1,sizeof(node)); 
				temp->dal->left=NULL;
				temp->dal->right=NULL;
				
				//Bu sefer dalindaki agirlik ilk olusturulan agac ile harfin frekans toplami oluyor.
				temp->dal->agirlik = agac->dal->agirlik + temp1->harf_adet; 			
				
				temp->dal->left = agac->dal; //Dalin sol dallanmasina direkt olarak ilk agac veriliyor
				temp->dal->kontrol_sol = 0; //Bir harf atamasi yapmadigimiz icin kontrol 0 yapiliyor ki burada bir harf olmadigini bilelim
			
				temp->dal->sag_cocuk = temp1->harf;//Dalin direkt sag cocuguna harfimizi atiyoruz
				//Sag dallanmaya gidemiyoruz cunku elimizde o dala uygun bir veri tiði bulunmuyor.
				temp->dal->kontrol_sag = 1;	 //Harf atamasi yaptigimiz icin sag kontrolu 1 yapiyoruz
				
				iter_agac->next = temp;	//Yeni agacimizi en sona ekliyoruz 
				iter_agac = iter_agac->next;		
				
				Agac *agac_sil = agac; //Sistemden ilk agaci siliyoruz.
				agac = agac->next;
				free(agac_sil);				
								
				harfler = temp1->next; //Harflerin baslangicini da degistiyoruz.Ele alinmamis yeni harfi getiriyoruz.
				free(temp1); //Ilk harfi bellekten siliyoruz
				if (kontrol == 1) //Eger temp2 == NULL ise bu if blogunda islemler yapilip bu ife girilip geri yukariya donuluyor.
					goto geri_donus;			
			}			
		}	
	}	
	
	iter_agac = agac; //Agacin sonuna yeni agaclar ekleyecigimiz icin en son agacimizi buluyoruz.
	while (iter_agac->next!=NULL)
		iter_agac = iter_agac->next;
			
	while (agac->next!=NULL) //Elimizde harfler bittikten sonra artik tek ana agac yapmak icin bu while dongusu kullaniliyor.
	{	
		Agac *temp1 = agac;
		Agac *temp2 = agac->next;
		Agac *temp = (Agac *)calloc(1,sizeof(Agac)); //Yeni agac olusturuyoruz
		temp->dal = (node *)calloc(1,sizeof(node)); //Yeni agacimizin dalini olusturuluyoruz
		temp->dal->left = agac->dal; //Agacimizin soluna ilk agacin dalini veriyoruz
		temp->dal->kontrol_sol = 0; //Harf eklemeyip bi dal ekledigimiz icin kontrol_sol u 0 yapiyoruz.
		temp->dal->right = agac->next->dal; //Agacimizin sagina ikinci agacin dalini veriyoruz
		temp->dal->kontrol_sag = 0; //Harf eklemeyip bi dal ekledigimiz icin kontrol_sag i 0 yapiyoruz.
		
		temp->dal->agirlik = agac->dal->agirlik + agac->next->dal->agirlik; //Yeni agacimizin dal agirligini ilk 2 dalin agirligi yapiyoruz
		temp->next=NULL; //En sona ekleyecigimiz icin next' i NULL yapiliyor.
		
		iter_agac->next = temp; //Son agacimizin sonuna yeni olusturulan agacimizi ekliyoruz
		iter_agac = iter_agac->next; //Son agac yeni olusturulan agac yapiliyor.
		agac = agac->next->next;	//Agac baslangici 2 saga kaydiriliyor.	
		
		free(temp1);//Kaydirilan 2 agac sistemden siliniyor
		free(temp2);
	}
	
	FILE *filepointer_agac = fopen("Agac.txt","w");
	FILE *filepointer_preorder = fopen("Preorder_Siralama.txt","w");	
	pre_order(agac->dal,filepointer_preorder,filepointer_agac); //Agaci Preorder Olarak Dosyaya Basiyoruz.
	fclose(filepointer_preorder);
	fclose(filepointer_agac);
	
	char temsil_bit[] = {' ',' ',' ',' ',' '}; //Harflerin Ifade Bitlerini Bulmak Icin Bir Dizi Olusturuyoruz
	i=0; //Index Kayma Islemi Icin Bir Index Tutucu Koyuyoruz.	
	Harflerin_Temsili(agac->dal,temsil_bit,i);	
	
	printf("************************************************************\n\nHarflerin Temsil Bitleri : \n");
	FILE *file_temsil = fopen("Harflerin_Temsilleri.txt","w");
	iter_temsil = temsil;	
	while (iter_temsil!=NULL)
	{
		printf("\tHarf : %c --> Bit : %s\n",iter_temsil->harf,iter_temsil->temsil_bit);
		fprintf(file_temsil,"Harf : %c --> Bit : %s\n",iter_temsil->harf,iter_temsil->temsil_bit);
		iter_temsil = iter_temsil->next;
	}
	fclose(file_temsil);
	
	printf("\n************************************************************\n");	
	printf("\nGirilen ( %s ) Cumlesinin Bitler Olarak Karsiligi : \n\t",cumle);	
	for (i=0;i<sizeof(cumle);i++)
	{
		iter_temsil = temsil;
		while (iter_temsil!=NULL)
		{
			if (cumle[i] == iter_temsil->harf)
			{
				printf("%s/",iter_temsil->temsil_bit);
				break;					
			}
			iter_temsil = iter_temsil->next;				
		}		
	}		
	return 0;	
}

void Harflerin_Temsili(node *agac,char temsil_bit[],int i)
{
	if (agac == NULL ) //Eger Son Dala Gelindiyse Return Atilip Bir Ust Dala Kayiliyor
		return;
	if (agac->kontrol_sag == 1 ||  agac->kontrol_sol == 1) //Agacin herhangi bir dalinda cocugu var ise 
	{
		if (agac->kontrol_sag== 1 && agac->kontrol_sol == 1) // Iki dalinda da cocugu varsa 
		{
			if (temsil == NULL) //Temsil Bitleri En Basta Bos Ise Hic Temsil Biti Eklenmediyse
			{
				temsil_bit[i] = '1'; //Once Sag Cocugun Temsil Biti Ayarlaniyor
				temsil = (Temsil *)calloc(1,sizeof(Temsil));
				temsil->harf = agac->sag_cocuk; //Harfe Sag Cocuk Ataniyor
				temsil->next = NULL;
				strcpy(temsil->temsil_bit,temsil_bit); //Temsil Biti Kopyalaniyor.
				
				temsil_bit[i] = '0'; //Sonra Sol Cougun Temsil Biti Ayarlaniyor		
				Temsil *temp= (Temsil *)calloc(1,sizeof(Temsil));
				temp->harf = agac->sol_cocuk; //Harfe Sol Cocuk Ataniyor
				temp->next = NULL;
				strcpy(temp->temsil_bit,temsil_bit); //Temsil Biti Kopyalaniyor
				
				temsil->next = temp; //Baslangicin sonuna 2. temsil biti ekleniyor 
				iter_temsil = temp;
				
				temsil_bit[i] = ' '; //Temsil bitlerini ekledikten sonra bir ust indexe donecegimiz icin
				//Bu indexte veri kalmamalý bu yuzden indexteki temsil biti siliniyor.
				return;
			}
			else
			{
				Temsil *temp1 = (Temsil *)calloc(1,sizeof(Temsil));
				Temsil *temp2 = (Temsil *)calloc(1,sizeof(Temsil));
				 
				temsil_bit[i] = '1';//Once Sag Cocugun Temsil Biti Ayarlaniyor		 		
				temp1->harf = agac->sag_cocuk; //Harfe Sag Cocuk Ataniyor
				temp1->next = NULL;
				strcpy(temp1->temsil_bit,temsil_bit); //Temsil Biti Kopyalaniyor.
				iter_temsil->next = temp1; //Son Temsil Bitinin yanina buradaki temsil biti ekleniyor ve iter bir kaydiriliyor.
				iter_temsil = iter_temsil->next;
				
				temsil_bit[i] = '0';//Once Sol Cocugun Temsil Biti Ayarlaniyor			 			
				temp2->harf = agac->sol_cocuk;  //Harfe Sol Cocuk Ataniyor
				temp2->next = NULL;
				strcpy(temp2->temsil_bit,temsil_bit); //Temsil Biti Kopyalaniyor.
				iter_temsil->next = temp2; //Son Temsil Bitinin yanina buradaki temsil biti ekleniyor ve iter bir kaydiriliyor.
				iter_temsil = iter_temsil->next;
				
				temsil_bit[i] = ' ';	//Temsil bitlerini ekledikten sonra bir ust indexe donecegimiz icin
				//Bu indexte veri kalmamalý bu yuzden indexteki temsil biti siliniyor.				
				return;
			}
		}
		else if (agac->kontrol_sol == 0 && agac->kontrol_sag == 1)
		{
			temsil_bit[i] = '1'; //Once Sag Cocugun Temsil Biti Ayarlaniyor		
			Temsil *temp= (Temsil *)calloc(1,sizeof(Temsil));
			temp->harf = agac->sag_cocuk; //Sag Cocugun Degeri Ataniyor
			temp->next = NULL;
			strcpy(temp->temsil_bit,temsil_bit); ///Temsil Biti Kopyalaniyor.
			
			if (temsil == NULL) //Eger Temsil Biti Bos Ise Bu Bit Baslangic Biti Yapiliyor
			{
				temsil = temp;
				iter_temsil = temsil;
			}
			else //Eger Temsil Biti Bos Degilse Bu Bit En Son Bit Yapiliyor ve Iter Bir Kaydiriliyor
			{
				iter_temsil->next = temp;
				iter_temsil = iter_temsil->next;
			}					
		}
		else if (agac->kontrol_sol == 1 && agac->kontrol_sag == 0 )
		{			
			temsil_bit[i] = '0'; //Once Sol Cocugun Temsil Biti Ayarlaniyor	
			Temsil *temp= (Temsil *)calloc(1,sizeof(Temsil));
			temp->harf = agac->sol_cocuk; //Sol Cocugun Degeri Ataniyor
			temp->next = NULL; 
			strcpy(temp->temsil_bit,temsil_bit); ///Temsil Biti Kopyalaniyor.
			
			if (temsil == NULL) //Eger Temsil Biti Bos Ise Bu Bit Baslangic Biti Yapiliyor
			{
				temsil = temp;
				iter_temsil = temsil;
			}	
			else //Eger Temsil Biti Bos Degilse Bu Bit En Son Bit Yapiliyor ve Iter Bir Kaydiriliyor
			{
				iter_temsil->next = temp;
				iter_temsil = iter_temsil->next;
			}			
		}
	}	
	temsil_bit[i] = '0'; //Agacin Solundan Ilerleyecigimiz Icin Temsil Biti 0 Yapiliyor.
	Harflerin_Temsili(agac->left,temsil_bit,i+1);
	temsil_bit[i] = '1'; //Agacin Sagindan Ilerleyecegimiz Icin Temsil Biti 1 Yapiliyor.
	Harflerin_Temsili(agac->right,temsil_bit,i+1);	
}

Harfler *Node_Sirala(Harfler *harfler,int *kontrol)
{
	Harfler *harfler_iter = harfler;
	Harfler *prev; //Oncekini tutmak icin koyuldu
	Harfler *temp;
	
	while (harfler_iter->next!=NULL)
	{
		if (harfler_iter->harf_adet > harfler_iter->next->harf_adet) //Ilk dugumun frekansi bir sonrakinden fazla ise 
		{
			if (harfler_iter == harfler) //Eger ilk dugum baslangic ise
			{
				temp = harfler_iter->next;
				harfler_iter->next = temp->next; //Baslangic ile bir sonraki dugum yer degistiriyor ve geriye bir yeni baslangic donduruluypr
				temp->next = harfler_iter;
				return temp;			
			}
			else //Eger ilk dugum baslangic degilse ilk dugum ile sonraki yer degistiriyor. Burda onceki dugumu de kullaniyoruz.
			{
				temp = harfler_iter->next;
				harfler_iter->next = temp->next;
				prev->next = temp;
				temp->next = harfler_iter;
				return harfler;													
			}
		}
		prev = harfler_iter; //Prev her degisimden once tutuluyor
		harfler_iter = harfler_iter->next;
	}	
	*kontrol=1; //Eger hic degisim olmazsa kontrol 1 yapilarak dongu sona erdiriliyor.
	return harfler;
}

void pre_order(node *agac,FILE *filepointer,FILE *filepointer_agac)
{	
	if (agac== NULL)
		return;		
	
	fprintf(filepointer_agac,"Agac Deger : %d - ",agac->agirlik);
	if (agac->kontrol_sag == 1 || (agac->kontrol_sag == 0 && agac->right!= NULL ) )
	{
		if (agac->kontrol_sag == 1)
			fprintf(filepointer_agac,"Sag Cocugu : Var - Sag Cocuk Degeri : %c - ",agac->sag_cocuk);
		else
			fprintf(filepointer_agac,"Sag Cocugu : Var - Sag Cocuk Degeri : Yeni Bir Dal - ");
	}
	if (agac->kontrol_sol == 1 || (agac->kontrol_sol == 0 && agac->left!= NULL) )
	{
		if (agac->kontrol_sol == 1)
			fprintf(filepointer_agac,"Sol Cocugu : Var - Sol Cocuk Degeri : %c",agac->sol_cocuk);
		else
			fprintf(filepointer_agac,"Sol Cocugu : Var - Sol Cocuk Degeri : Yeni Bir Dal");
	}	
	fprintf(filepointer_agac,"\n");	
	if (agac->kontrol_sol == 1) //Kokun Sol Cocugu Var Ise Dosyaya Basiliyor.
	{
		fprintf(filepointer,"%c -- ",agac->sol_cocuk);
	}
	if (agac->kontrol_sag == 1) //Kokun Sag Cocugu Var Ise Dosyaya Basiliyor.
	{
		fprintf(filepointer,"%c -- ",agac->sag_cocuk);
	}		
	pre_order(agac->left,filepointer,filepointer_agac); //Preorder Dolasmak Icýn Once Kok Basiliyor , Sonra Sol , Sonra Sag
	pre_order(agac->right,filepointer,filepointer_agac);		
}
