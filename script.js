document.addEventListener("DOMContentLoaded", () => {
    // Seleciona todos os botões de coleta
    const botoesColeta = document.querySelectorAll(".btn-collect");

    botoesColeta.forEach((botao) => {
        botao.addEventListener("click", (event) => {
            // Encontra o card de doação correspondente ao botão clicado
            const cardDoacao = event.target.closest(".donation-card");
            
            // Simula o efeito visual de remoção da fila (fade-out)
            cardDoacao.style.transition = "all 0.5s ease";
            cardDoacao.style.opacity = "0";
            cardDoacao.style.transform = "scale(0.9)";

            setTimeout(() => {
                cardDoacao.remove();
                alert("Doação desenfileirada com sucesso! Logística de coleta iniciada.");
                
                // Verifica se a fila ficou vazia
                const filaRestante = document.querySelectorAll(".donation-card");
                if (filaRestante.length === 0) {
                    const container = document.querySelector(".queue-container");
                    container.innerHTML = "<p style='grid-column: 1/-1; text-align: center; color: #7f8c8d;'>Não há mais doações pendentes na fila.</p>";
                }
            }, 500);
        });
    });
});