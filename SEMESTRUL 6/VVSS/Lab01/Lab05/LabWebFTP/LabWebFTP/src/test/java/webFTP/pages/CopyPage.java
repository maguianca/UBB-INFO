package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;

public class CopyPage extends PageObject {

    @FindBy(name = "targetdirectory")
    private WebElementFacade targetDirectoryInput;

    @FindBy(xpath = "//*[@id=\"CopyForm\"]/a[2]/img")
    private WebElementFacade copyButton;

    public void enter_target_directory(String path) {
        targetDirectoryInput.clear();
        targetDirectoryInput.type(path);
    }

    public void click_copy_confirmation() {
        copyButton.click();
    }
}
