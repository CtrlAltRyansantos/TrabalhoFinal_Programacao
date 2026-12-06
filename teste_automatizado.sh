path_output="outputs/output_saida"
path_resposta="Casos_de_Teste/saida"
executavel="./bin/main.exe"

if (( $# == 2 )); then
    inicio=$1
    fim=$2
elif (( $# == 1)); then
    inicio=1
    fim=$1
else
    inicio=1
    fim=100
fi


for ((i = $inicio; i <= $fim; i++)) do
    n=$(printf "%04d" $i)
    "$executavel" $i > /dev/null;

    if diff -q "$path_output-$n.txt" "$path_resposta-$n.txt" > /dev/null; then
        echo "entrada-$n OK"
    else
        echo "entrada-$n FALHOU"
    fi
done