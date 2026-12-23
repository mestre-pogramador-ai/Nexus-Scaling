# CAPTURE_SYSTEM — Sistema de captura

## Caminho principal

Windows Graphics Capture (WGC), com integração Direct3D. A implementação deve preferir frames em recursos GPU e evitar cópias desnecessárias.

## Seleção de janela

- Enumerar janelas visíveis e elegíveis.
- Mostrar título e processo quando disponível.
- Tratar títulos vazios e processos encerrados.
- Não confiar somente no título para identidade.
- Revalidar a janela antes de iniciar captura.
- Atualizar a lista quando janelas surgirem ou desaparecerem.

## Limitações a testar

- janela minimizada;
- janela protegida;
- conteúdo DRM;
- processo elevado em relação ao aplicativo;
- aplicativos UWP/Win32;
- jogo com janela sem bordas;
- janela redimensionada;
- janela movida entre monitores;
- alta taxa de atualização;
- mudança de HDR;
- fechamento inesperado.

Não contornar proteção ou anti-cheat. Se uma janela não puder ser capturada, informar o usuário.

## Ciclo de vida

1. Seleção.
2. Validação.
3. Criação da sessão.
4. Recepção de frames.
5. Tratamento de resize/formato.
6. Encerramento controlado.
7. Liberação de recursos.

## Critérios de aceite V0.1

- Captura de uma janela de teste.
- Recepção contínua de frames.
- Tratamento de resize.
- Encerramento sem crash.
- Mensagens de erro úteis.
- Janela de saída excluída da captura.
