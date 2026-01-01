maxIm = 496;
for im = 0 : maxIm
    x = load(["pos_" num2str(im) ".txt"]);
    plot(x(:,1), x(:,2), ".r", "markersize", 6)
    set(gca, 'xlim', [0,40])
    set(gca, 'ylim', [0,40])
    axis equal off
    drawnow
    print ("-dpng", ["pos_" sprintf("%04d",im) ".png"])
end
