package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;

public class RenamePage extends PageObject {

    @FindBy(name = "newNames[1]")
    private WebElementFacade newNameInput;

    @FindBy(xpath = "//*[@id=\"RenameForm\"]/a[2]/img")
    private WebElementFacade renameButton;

    public void enter_new_name(String name) {
        newNameInput.clear();
        newNameInput.type(name);
    }

    public void click_rename_confirmation() {
        renameButton.click();
    }
}
