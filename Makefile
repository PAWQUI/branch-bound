CC     = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=199309L
TESTE = 

abey: t2.c
	$(CC) $(CFLAGS) -o abey t2.c

teste:
	@echo ""
	@echo "Sem Flag: Função B_Matching"
	./abey < $(TESTE)
	@echo ""
	@echo "Flag -f: Desligando cortes de viabilidade"
	./abey -f < $(TESTE)
	@echo ""
	@echo "Flag -o: Desligando cortes de otimidade"
	./abey -o < $(TESTE)
	@echo "Flag -a: Função dada"
	./abey -a < $(TESTE)
	@echo "Flag -f -a: Função dada com cortes de viabilidade"
	./abey -a -f < $(TESTE)
	@echo ""
	@echo "Flag -f -o: Função dada com cortes de otimidade"
	./abey -a -o < $(TESTE)
	

	

	
	

clean:
	rm -f abey
